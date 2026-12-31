# 0107: Pin the original LH as a submodule and move CNOR to C11

CNOR maintains a C99 rewrite of LH in `libs/lh`. Two libraries with the same
purpose and different names cost more than they give. CNOR will return to the
original LH, which is written in C11. This is the first step only:

- `external/lh` is a submodule of `darwin128K/lh`, pinned at `4ca973b7` on the
  `0.5.0` branch.
- CNOR projects, the Meson build and the module host tool now use ISO C11
  without extensions. This supersedes the language choice in decision 0004.
  `libs/lh` stays C99 until it is removed.
- `CNOR_BUILD_LH_SUBMODULE` builds the submodule for the selected target. It
  is off by default, and no CNOR project links the library yet.

The option disables the LH operating-system layer, tests and documentation. A
native profile also disables thread-local storage, floating-point `lh_real_t`
and compiler atomics. LH otherwise exports SSE flags to every consumer on x86;
the option prevents this, because the kernel does not enable SSE. The submodule
itself is not modified.

## Known obstacles for the migration

- Both libraries define `lh_bool_t`, as `_Bool` here and as a byte in the
  original. One translation unit cannot include both. CNOR headers use the type
  everywhere, so projects cannot simply switch one after another.
- A conversion to the byte type truncates: `0x100` becomes false.
- The original headers need compiler headers such as `limits.h`. Native builds
  with `-nostdinc` therefore cannot use them.
- The submodule requires CMake 3.13 and has no Meson build.

## Verification

- The C11 build passes 498 CTest and 464 Meson tests on Windows, and a Clang
  build without standard headers. Standalone projects, include isolation,
  Doxygen, formatting and namespace checks pass.
- The x86 and ARM QEMU profiles and the NOR XIP profile pass. DB2010 is only
  compiled; it was not run on a device.
- The submodule compiles for Windows, x86 and ARM926. A freestanding probe
  using its memory, CRC-32 and byte-order functions links without libc on x86
  and ARM. The probe was linked, not executed. GCC reports `duplicate 'const'`
  warnings in the original sources.
- The new `lh-submodule` CI job has not been run yet.
