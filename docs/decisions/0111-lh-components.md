# 0111: Take LH as separate components

LH is now laid out like CNOR: `components/core`, `draw`, `net`, `data`, `rail`,
`os` and `ui`, each a CMake project with its own headers, sources and tests.
This continues [decision 0110](0110-lh-core.md), which split only the build.

CNOR still links `lh_core` alone. The include folder of `lh_core` now holds only
its own headers, so including a header of another part of LH no longer compiles
in CNOR. Before, it failed at the link, or not at all for a macro or a type.

Include names and function names did not change, so no C source of CNOR changed.
Only the Doxygen include path moved to `libs/lh/components/core/include`.

## Verification

- Windows: 453 CTest and 419 Meson tests pass.
- Linux: all six projects build and pass their tests separately, and the whole
  tree passes in Debug.
- QEMU: every x86 and ARM Versatile profile and the NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
