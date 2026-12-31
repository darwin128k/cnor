# 0110: Link only the foundation of LH

LH is now built in three parts: `lh_core`, `lh_draw` and `lh`, which holds the
rest and brings both. CNOR links `lh_core`. It has the types, memory, strings,
math, runtime, hashes and crypto that CNOR uses, and it depends on nothing above
itself. Drawing, fonts, network, web and data formats are no longer compiled.

Headers and function names did not change, so no C source of CNOR changed. A
forgotten dependency on another part of LH now fails to link.

The kernels do not get smaller: the linker already dropped unused LH code. Only
the build gets faster. A clean build with eight jobs in Linux:

| Build | LH sources | Time before | Time after |
| --- | --- | --- | --- |
| ARM Versatile | 371 to 180 | 10.1 to 11.1 s | 6.1 to 6.8 s |
| Hosted, with tests | 371 to 180 | 16.1 to 16.4 s | 11.8 to 12.1 s |

## Verification

- Windows: 453 CTest and 419 Meson tests pass.
- Linux: all six projects build and pass their tests separately, and the whole
  tree passes in Debug.
- QEMU: every x86 and ARM Versatile profile and the NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Formatting, namespace and Doxygen checks pass.
