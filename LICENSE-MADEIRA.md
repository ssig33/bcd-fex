# Licensing of Madeira's modifications

This repository is a fork of [FEX-Emu](https://github.com/FEX-Emu/FEX). **The upstream licence
is unchanged and continues to apply to all upstream code.** See `LICENSE`.

## What is licensed how

| Code | Licence |
|---|---|
| All upstream FEX-Emu code | as in `LICENSE` (MIT) — unchanged |
| Modifications and new files authored for **Madeira** by Will Faust | **GPL-3.0-or-later** |

Where a file contains both, the file as a whole may only be distributed under
terms compatible with GPL-3.0-or-later, because the GPL-covered contributions
cannot be separated from it. The underlying upstream code remains available
under MIT **from upstream**, and nothing here withdraws that.

## Why

The intent is that derivatives of this work which are *distributed* remain open
source. MIT permits a proprietary derivative; the GPL does not. MIT is
GPL-compatible, so combining them this way is permitted.

Three limits, stated plainly rather than left implied:

- The GPL constrains **distribution**. It does not restrict private
  modification, internal use, or a separate program that merely invokes this
  one.
- **Modifications published earlier, while this repository presented itself as
  MIT, were granted under MIT. That grant cannot be revoked.** Only
  contributions made from 2026-08-28 onward are GPL-only. Anyone who already has a
  copy keeps their MIT rights to it.
- It cannot stop anyone independently reimplementing the same ideas.

## Contributing

Contributions are accepted under **GPL-3.0-or-later**. See `CONTRIBUTING.md`.

## Additional permission for the Apple Metal Shader Converter (adopted 2026-09-24)

The Madeira-authored modifications and new files in this repository (the
commits by Will Faust) are offered under GPL-3.0-or-later **with** the
following additional permission, reproduced here in full so this grant is
self-contained. Upstream code keeps its own licence and notices and needs
no exception. Prepared 2026-09-16; the copyright holder adopted it on
2026-09-24, as recorded in the adoption line of the top-level Madeira
repository's LICENSE-EXCEPTION.md, before any public push.

### Madeira Converter Exception, version 1 (of 2026-09-16; in effect from the adoption recorded in the top-level LICENSE-EXCEPTION.md)

Additional permission under GNU GPL version 3 section 7.

If you modify this Program, or any covered work, by linking or combining it
with the Apple Metal Shader Converter dynamic library
(libmetalirconverter.dylib, in any version) or with Apple's Metal,
Foundation, CoreGraphics, QuartzCore, UIKit, AppKit and related system
frameworks, or with modified versions of those libraries, the licensors of
this Program grant you additional permission to convey the resulting work.
Corresponding Source for a non-source form of such a combination shall
include the source code for the parts of the Program used in the
combination, but need not include the source code of those Apple libraries.
This permission does not extend to those libraries, which remain subject to
Apple's own licence terms. You may remove this additional permission from
copies you convey, as GPL-3.0 section 7 allows.

## Third-party contributions

Contributed under `CONTRIBUTING.md` (GPL-3.0-or-later with the Madeira
Converter Exception) and signed off under the DCO; copyright stays with the
author.

- **125hz**, merged 2026-09-29 from pull requests #2, #3 and #4 (32-bit WOW64
  guests on the iOS host): `479da619c`, `d8f9d483c`, `e936d2c6d`,
  `c97be2836`, `b8cd63b23`, `4585944ba`, `da7addf5a`, and their merge
  commits. The two files they add, `Source/Windows/WOW64/IosMonoBridge.cpp`
  and `Source/Windows/WOW64/IosTeb.h`, carry the author's own MIT notice
  (SPDX), which is GPL-compatible.

- Taken from Madeira's FEX fork (`willfaust/FEX`, branch `ios-port-2607`) after the two forks diverged on 2026-10-15, or just before
  it where this fork did not yet have them, with the authors kept in the commit history; Madeira accepts contributions
  under `CONTRIBUTING.md` (GPL-3.0-or-later with the Madeira Converter Exception), and the copyright stays with the author. The first hash is the commit in this
  fork, the second the same commit in Madeira's fork. **125hz**: `7b3d7edb465` (`68bb21cf49e`), 2026-10-11, hot SMC pages for
  data that shares a page with code (this fork's version is adapted, and its behaviour is opt-in); `623756c9aec` (`e6055c96e5b`),
  2026-10-25, the same for the WOW64 module. **Ixion**: `e6ac5f36a5e` (`2934fa4527f`), 2026-10-19, keep x86 loads whose value is
  unused; `fff046661fc` (`dfcc614901d`), 2026-10-19, LookupCache: invalidate L1 entries under every dynamic L1 size. The pin moved to
  them on 2026-11-05.

- Taken on 2026-11-14 from Madeira's FEX fork, branch `codex/fex-runtime-consolidation` (not yet on its `ios-port-2607`), with the
  author kept in the commit history: sixteen commits by **intraducine** (2026-10-28 to 2026-11-12) that keep the 64-bit integer of an
  x87 `FILD m64` exact for `FISTP m64` in reduced-precision x87, through FXSAVE / FNSAVE images and WOW64 and signal contexts.
  Madeira's hashes, oldest first: `ad1a3db3508`, `d8c471d121f`, `a3814bdcfbb`, `fbfd6a96a3a`, `1db8f15cf7b`, `3da133a2f02`,
  `ba856bf37a1`, `70f953e739c`, `7d760b69113`, `f183e376a0d`, `a39fc7d3380`, `b578cd3caf8`, `755d3647f24`, `f98f561bcca`,
  `e1ee43c33f5`, `1de436303ff`; this fork's commits have the same subjects and author. The first of them ports the Playport
  authors' work (`playportdev/playport` commit `412de5f8c0bdd26d84e0127eb5776ba992e3b152`), who keep the copyright in their
  changes: GPL-3.0-or-later with the Madeira Converter Exception, see `docs/playport-port.md`. In this fork the behaviour is
  opt-in (`MADEIRA_FEX_X87_EXACT_INT64=1`), the integers are kept at the end of the JIT's frame instead of the CPU state, and
  Madeira's `01c5e4b0fbd` (full x87 precision for every ARM64EC process) is not taken.

## Changes from BCD's build-time scripts

BCD 0.1.1023 (https://github.com/ssig33/bcd-games, commit `d1415bbc`) changed this tree at build time with scripts in its
`tools/`. Each of those changes is a commit here whose message ends with `Origin: tools/<script> of BCD 0.1.1023`. Under
each script are its commits and its header as it stood in BCD 0.1.1023. A script without a header carried none; that
repository's `LICENSE`, `LICENSE-EXCEPTION.md` and `LICENSE-BCD.md` apply to it. Third-party portions are also listed in
that repository's `THIRD-PARTY-NOTICES.md`.

- `patch-fex-ios-alias-capacity.py`: `17205b7d2d` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-allocwatch-clear.py`: `cb10f11b7a` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-apple-features.py`: `c9ded39860` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-or-later
  > Portions copyright 2026 Ascension1634 (thebcd69/bcd-games pull request #95);
  > modified by BCD (thebcd69), 2026-12-14: opt-in default off (MADEIRA_FEX_APPLE_FEATURES=1)
  > to preserve existing device classes unless explicitly opted in.

- `patch-fex-ios-avx-high.py`: `ec45cbf1f6` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-callret-lean.py`: `101b253401` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > Portions copyright 2026 The Porthole authors: code taken from https://github.com/tylerkaska112/Porthole (commit 99ec315,
  > patches/0143-fex-lean-callret.patch: its changes to JIT.cpp and JITClass.h) under GPL-3.0-or-later and modified for BCD in
  > November 2026. See THIRD-PARTY-NOTICES.md.

- `patch-fex-ios-callret-small.py`: `d5ecce3a33` (`bcd/xtajit64`)
- `patch-fex-ios-cpuid-classic.py`: `3935d87aed` (`bcd/xtajit-wow64`), `162b8aacfb` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-dep-promote-stale.py`: `17e2914f8c` (`bcd/xtajit-wow64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-ec-exit-pool.py`: `a526410969` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-ec-teardown-ctx.py`: `a7d939e4f3` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-exec-recheck.py`: `1d214ef370` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.
  > Portions copyright 2026 sky9662 (bcd-games #73), adapted by BCD on 2026-12-02.

- `patch-fex-ios-exit-runaway.py`: `dd2f75cb92` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-flush-selfshared.py`: `cc2538a611` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-inval-null-thread.py`: `473dd50d0c` (`bcd/xtajit-wow64`), `960c717abb` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-launcher-smc.py`: `2937bb2d55` (`bcd/xtajit64`)
- `patch-fex-ios-lookup-cache-nomem.py`: `21abd34089` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply. See LICENSE-BCD.md.

- `patch-fex-ios-memmove-exit-thunk.py`: `0b0ca3f379` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-moffs-rip.py`: `9638165378` (`bcd/xtajit-wow64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-mono-bp-unlocked-miss.py`: `9e8f735c21` (`bcd/xtajit64`)
- `patch-fex-ios-notify-nocpuarea.py`: `8fd0c9eb7b` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-pool-alloc-null.py`: `314f81e4de` (`bcd/xtajit-wow64`), `3e2a211a73` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-process-term.py`: `430aeac44e` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-processorid.py`: `ea5447c6d0` (`bcd/xtajit-wow64`), `90048a25d6` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-readfile-rwx.py`: `20fff3828e` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-repne-bit-ops.py`: `ad69ef8a55` (`bcd/xtajit-wow64`), `901092ea9d` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-rpmalloc-span8.py`: `eda98027c4` (`bcd/xtajit64`)
- `patch-fex-ios-section-skip.py`: `8a837b1c7c` (`bcd/xtajit-wow64`), `c2ee0bd058` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.
  > Portions copyright 2026 Dragooon: code taken from https://github.com/willfaust/FEX (pull request #40, commit 71d78809: no invalidation for an
  > unmapped section that was never executable; the sub-floor check follows the same pull request's commit e6906d84) under GPL-3.0-or-later with
  > the Madeira Converter Exception and modified for BCD in November 2026. BCD's terms above do not apply to those lines. See THIRD-PARTY-NOTICES.md.

- `patch-fex-ios-smc-host-granule.py`: `61ad2c69a4` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-or-later
  > Copyright 2026 Ascension1634 (thebcd69/bcd-games pull request #95);
  > carried by BCD (thebcd69), 2026-12-14.

- `patch-fex-ios-spin-park.py`: `7b419a43fb` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-or-later
  > Portions copyright 2026 Ascension1634 (thebcd69/bcd-games pull request #95);
  > modified by BCD (thebcd69), 2026-12-14: save/restore x18 on the stack across
  > Darwin svc #0x80 instead of a caller-saved scratch register.

- `patch-fex-ios-split-lock.py`: `095450ee9b` (`bcd/xtajit-wow64`), `ad78146dcc` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-or-later
  > Copyright 2026 Russell Barton
  > Modified by BCD (thebcd69), 2026-11-11: the switch is off unless exactly 1.

- `patch-fex-ios-thread-init-nomem.py`: `6f69fd3cbf` (`bcd/xtajit-wow64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-threadterm-clear-area.py`: `3e17a4b650` (`bcd/xtajit64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-wow-recursive-tcm.py`: `f513014a76` (`bcd/xtajit-wow64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

- `patch-fex-ios-wow-smc-log.py`: `b6ad62a488` (`bcd/xtajit-wow64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply. See LICENSE-BCD.md.

- `patch-fex-ios-wow-threads-ctor.py`: `0c376e7cf3` (`bcd/xtajit-wow64`)

  > SPDX-License-Identifier: GPL-3.0-only
  > Copyright 2026 thebcd69 (BCD)
  > BCD Material: additional terms under GPL-3.0 section 7 apply; see LICENSE-BCD.md.

