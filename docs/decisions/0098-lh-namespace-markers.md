# 0098: Make LH namespace markers mean what they say

A `.namespace-ignore` marker excludes its directory's name from the
namespace. Every LH component carried one, so by its own markers
`components/bit/ops` contributed no name, while its symbols are
`lh_bit_ops_*`. The check required these markers, because the component path
was treated as packaging that the inner `lh/bit/ops` path repeated.

Remove the markers from all semantic component directories. Layout
directories keep theirs. The check now derives the namespace from the
unmarked component path and requires the paths below `include/lh`, `src/lh`
and `tests/src/lh` to start with it. A false or forgotten marker fails.

The primitive contracts (`lh/bool.h`, `lh/null.h`, sizes, addresses and
fixed-width integers) have no component name in their paths. They move from
`components/base` to `components/core`, the only transparent component. The
original LH follows the same rule: its `core` is never part of a name.
`components/base/type` stays, and `base` now truthfully contributes to
`lh/base/type.h`. The build target `lh_base` becomes `lh_core`; no alias
remains, since all consumers are in this repository.

No header path, C symbol, type or option changes.

Verification: the check accepts the repository and rejects a false marker on
`math` or `binary`, a missing marker on `core` and a missing layout marker.
493 CTest and 459 Meson cases pass on Windows x64. In WSL, all projects
build and test alone, all x86 and ARM Versatile QEMU profiles and the NOR XIP
check pass, DB2010 builds, and Doxygen reports no warnings.
