// SPDX-License-Identifier: MIT
#include "Interface/Core/LookupCache.h"
#include "Interface/Core/SharedCodeBufferManager.h"

#include <utility>
#include <FEXCore/fextl/memory.h>
#include <FEXCore/Utils/AllocatorHooks.h>
#include <FEXCore/Utils/LogManager.h>
#include <FEXCore/Utils/MathUtils.h>

#if defined(__linux__)
#include <FEXCore/Utils/PrctlUtils.h>
#endif

namespace FEXCore::CPU {
static constexpr size_t INITIAL_CODE_SIZE = 1024 * 1024 * 16;
// We don't want to move above 128MB atm because that means we will have to encode longer jumps
static constexpr size_t MAX_CODE_SIZE = 1024 * 1024 * 128;

CodeBuffer::CodeBuffer(size_t Size, bool ShouldBeNamed)
  : AllocatedSize(Size) {
  Ptr = static_cast<uint8_t*>(FEXCore::Allocator::VirtualAlloc(Size, true));
#ifdef FEX_IOS_HOST
    /* iOS-Madeira ml364: exec allocations come from the finite JIT pool, and
     * ml363 died exactly here — the pool was exhausted (bump 858/896MB,
     * freelist 0), VirtualAlloc returned garbage/NULL with LOGMAN_THROW
     * compiled out, and ClearCache scribbled the detection string through a
     * wild pointer on Chrome's GPU thread. Degrade before dying: halve the
     * request down to 1MB (freelist gaps often satisfy small carves), and if
     * even that fails force a fault at a recognizable address so the honest-
     * fault pipeline reports it instead of a random-looking wild write. */
    while (!Ptr && Size > 0x100000) {
      Size >>= 1;
      Ptr = static_cast<uint8_t*>(FEXCore::Allocator::VirtualAlloc(Size, true));
    }
    if (Ptr && Size != AllocatedSize) {
      LogMan::Msg::EFmt("[code-buffer] rev=ml364 exec alloc degraded 0x{:x} -> 0x{:x} (pool pressure)", AllocatedSize, Size);
      AllocatedSize = Size;
    }
    if (!Ptr) {
      LogMan::Msg::EFmt("[code-buffer] rev=ml364 EXEC ALLOC FAILED even at 0x{:x} — JIT pool exhausted; forcing honest fault at 0xdead", Size);
      *reinterpret_cast<volatile uint64_t*>(0xdeadULL) = Size;
    }
#endif
  LOGMAN_THROW_A_FMT(!!Ptr, "Couldn't allocate code buffer");

  // Protect the last page of the allocated buffer to trigger SIGSEGV on write access
  uintptr_t LastPageAddr = AlignDown(reinterpret_cast<uintptr_t>(Ptr) + Size - 1, FEXCore::Utils::FEX_PAGE_SIZE);
  if (!FEXCore::Allocator::VirtualProtect(reinterpret_cast<void*>(LastPageAddr), FEXCore::Utils::FEX_PAGE_SIZE,
                                          FEXCore::Allocator::ProtectOptions::None)) {
    LogMan::Msg::EFmt("Failed to mprotect last page of code buffer.");
  }

  if (ShouldBeNamed) {
    FEXCore::Allocator::VirtualName("FEXMemJIT", Ptr, Size);
  }

  // Huge-pages reduce the amount of iTLB misses dramatically when it works.
  FEXCore::Allocator::VirtualTHPControl(Ptr, Size, FEXCore::Allocator::THPControl::Enable);

  LookupCache = fextl::make_unique<GuestToHostMap>();

  CodeBufferEnd = Ptr + UsableSize();
  CodeBufferOffset = Ptr;
}

CodeBuffer::~CodeBuffer() {
  FEXCore::Allocator::VirtualFree(Ptr, AllocatedSize);
}

#ifdef FEX_IOS_HOST
  /* ml460 (#75): process-wide generation counter; read by the deferred-sweep
   * trigger (Core.cpp) and the sweeper (Module.cpp) via IosCodeBufferGeneration. */
  std::atomic<uint64_t> IosCodeBufferGenCounter {0};
  uint64_t IosCodeBufferGeneration() {
    return IosCodeBufferGenCounter.load(std::memory_order_acquire);
  }
#endif

SharedCodeBufferManager::SharedCodeBufferManager() {
  FEX_CONFIG_OPT(GlobalJITNaming, GLOBALJITNAMING);
  FEX_CONFIG_OPT(LibraryJITNaming, LIBRARYJITNAMING);
  FEX_CONFIG_OPT(BlockJITNaming, BLOCKJITNAMING);

  // Only name the JIT buffers if perf JIT naming is disabled.
  // `perf top` prefers VMA names over the JIT symbols file for some reason.
  // Breaks memory tracking when naming is enabled, but it's a debug feature so it isn't expected to be enabled by default.
  NameJITBuffers = !(GlobalJITNaming || LibraryJITNaming || BlockJITNaming);
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::AllocateNew(size_t Size) {
#if defined(__linux__)
  // MDWE (Memory-Deny-Write-Execute) is a new Linux 6.3 feature.
  // It's equivalent to systemd's `MemoryDenyWriteExecute` but implemented entirely in the kernel.
  //
  // MDWE prevents applications from creating RWX memory mappings.
  // This prevents FEX from doing anything JIT related, as FEX uses RWX for JIT memory mappings.
  //
  // A potential workaround to make FEX work with MDWE is to call mprotect every time we need to write or modify code.
  // Alternatively, FEX could use a memory mirror where one half is mapped as RW and the other is RX.
  //
  // Once MDWE is enabled with the prctl, the feature is sealed and it can /NOT/ be turned off.
  //
  // Status of MDWE is queried through prctl using `PR_GET_MDWE`:
  // -1: The kernel doesn't support MDWE
  // 0: MDWE is supported but disabled
  // >0: MDWE is enabled, hence prohibiting RWX mappings
  int MDWE = ::prctl(PR_GET_MDWE, 0, 0, 0, 0);
  if (MDWE != -1 && MDWE != 0) {
    LogMan::Msg::EFmt("MDWE was set to 0x{:x} which means FEX can't allocate executable memory", MDWE);
  }
#endif

  auto Buffer = fextl::make_shared<CodeBuffer>(Size, NameJITBuffers);

#ifdef FEX_IOS_HOST
  fextl::shared_ptr<CodeBuffer> Retired;
  {
    std::scoped_lock lk {LatestMutex};
    Retired = std::exchange(Latest, Buffer);
    Published.store(Buffer.get(), std::memory_order_release);
  }
  const auto Generation = IosCodeBufferGenCounter.fetch_add(1, std::memory_order_release) + 1;
  if (Generation <= 64) {
    LogMan::Msg::EFmt("[gen] alloc#{} size=0x{:x} prev_size=0x{:x} prev_use_count={} rev=ml460", Generation,
                      Buffer->TotalAllocationSize(), Retired ? Retired->TotalAllocationSize() : 0, Retired.use_count() - !!Retired);
  }
#else
  Latest = Buffer;
#endif

  OnCodeBufferAllocated(Buffer);

  return Buffer;
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::GetLatest() {
#ifdef FEX_IOS_HOST
  {
    std::scoped_lock lk {LatestMutex};
    if (Latest) {
      return Latest;
    }
  }
  AllocateNew(INITIAL_CODE_SIZE);
  std::scoped_lock lk {LatestMutex};
#else
  if (!Latest) {
    AllocateNew(INITIAL_CODE_SIZE);
  }
#endif
  return Latest;
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::StartLargerCodeBuffer() {
#ifdef FEX_IOS_HOST
  // The shared iOS pool determines the actual allocation, with bounded retries.
  return AllocateNew(MAX_CODE_SIZE);
#else
  if (!Latest) {
    // Allocate initial CodeBuffer and return it
    return GetLatest();
  }

  auto NewCodeBufferSize = GetLatest()->TotalAllocationSize();
  NewCodeBufferSize = std::min<size_t>(NewCodeBufferSize * 2, MAX_CODE_SIZE);
  return AllocateNew(NewCodeBufferSize);
#endif
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::StartMaximalCodeBuffer() {
  return AllocateNew(MAX_CODE_SIZE);
}
} // namespace FEXCore::CPU
