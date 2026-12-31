# 0108: Replace the C99 LH with the original library

`libs/lh` is removed. All CNOR projects now use the original C11 LH from the
`external/lh` submodule, pinned at `4ca973b7`. The submodule is not modified.
This completes decision 0107; its optional `CNOR_BUILD_LH_SUBMODULE` build is
gone because LH is now always built. The step was made at once: the two
libraries define `lh_bool_t` differently and cannot meet in one source file.

## Contracts

- Types and constants use the original names: `lh_u32_t`, `lh_usize_t`,
  `lh_uaddr_t`, `lh_null`, `lh_bool_true`, `LH_U32_T_MAX`.
- Every consumer links the single `lh` target. The separate targets, the
  `LH_POINTER_BITS` option and the Meson and CMake files of the old library no
  longer exist.
- LH provides byte order, CRC-32, UTF-8, alignment, power-of-two checks and
  memory operations.
- CNOR keeps what LH does not provide. `components/common` owns checked ranges,
  addition and multiplication, zero checks and contract-name comparison. UTF-16
  belongs to `fs`, framebuffer pixel sizes to `core`.

## Differences that need care

- `lh_bool_t` is a byte, so `0x100` converts to false. Clang's implicit
  conversion warning over the hosted build and GCC's `-Wconversion` over the
  x86, Versatile and DB2010 kernels found no wider value narrowed to it.
- `lh_addr_align_down` masks in the type of the alignment. Two page lookups
  combine a 64-bit address with a native-size page, so they cast the page.
- LH asserts non-null pointers in Debug builds, even for empty copies.
- LH limits contain casts and cannot be used in `#if`.

## Build

LH needs `limits.h` and similar freestanding headers. With GCC and Clang each
CNOR part is compiled with `-nostdinc` and only the header directories of the
compiler. This is now part of every build rather than a separate check.
LH headers are system headers for CNOR, so the strict warnings of CNOR apply to
its own code only. Its memory backend does not use a C library.

The minimum CMake version is 3.13. Meson translates the CMake project of LH and
therefore needs CMake as well.

## Verification

- Windows: 462 CTest and 428 Meson tests pass. The count is lower than before
  because the tests of the removed library went with it; the original LH has
  its own tests, which CNOR does not run.
- Linux: all seven projects build and pass their tests separately, and the
  whole tree passes in Debug, where the LH asserts are active.
- QEMU: every x86 and ARM Versatile profile and the NOR XIP profile pass,
  including FAT16, FAT32, device tree and signed modules.
- DB2010 is only compiled; it was not run on a device.
- Formatting, namespace and Doxygen checks pass. The changed CI workflow has
  not been run yet.
