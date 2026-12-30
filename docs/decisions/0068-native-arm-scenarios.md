# 0068 — Native ARM Versatile scenarios and the freestanding link of the FAT composition

## Decision

The native ARM scenarios were run for the first time, on the ARM926 Versatile/PB
board, with the cross toolchain the project declares. Running them found two
real defects in portable code and one gap in the native compositions. All three
are fixed, and every ARM composition the repository builds now passes in QEMU.

The toolchain is the one `cmake/toolchains/arm926.cmake` asks for:
`arm-none-eabi-gcc` with `-mcpu=arm926ej-s -marm -mfloat-abi=soft`, from the
Ubuntu packages `gcc-arm-none-eabi` 15:10.3-2021.07-4 (GCC 10.3.1) and
`binutils-arm-none-eabi` 2.38, with `qemu-system-arm` 6.2 and
`device-tree-compiler` 1.6.1.

### Defects found and fixed

- **An unset scalar in the second UTF-16 pass.** `cnor_text_utf16_to_utf8`
  measures the whole range first and rejects it on the first bad unit, so the
  second pass only ever sees valid input. The second pass did not check the
  decoder result, though, and a rejected unit would have left its scalar unset
  before it was encoded. GCC 10.3 for ARM refused the function under
  `-Werror=maybe-uninitialized`. The second pass now checks the decoder result
  and its scalar starts defined. Accepted input behaves exactly as before.
- **A libc call in a freestanding composition.** The FAT directory mechanism
  copied the pending long-name sequence with a whole-structure assignment. On
  ARM that assignment becomes a call to the C library `memcpy`, and the native
  compositions link no C library, so the FAT16 composition failed to link with
  an undefined `memcpy`. The sequence is now copied with the shared foundation
  mechanism `cnor_memory_bytes_copy`, and `cnor_fat` declares that dependency
  in its CMake file and in its Meson mirror. No CNOR code defines a standard C
  name.
- **A missing guard in the native flag sets.** Both native compositions now
  pass `-fno-tree-loop-distribute-patterns`, so the optimizer cannot turn a
  copy or clear loop into a call to `memcpy` or `memset`. The record copy loops
  of the FAT directory mechanism were the second source of such calls.

## Boundaries

- No contract changed. The filesystem contract, the block contract and every
  public header are as decision 0066 left them; the fixes are inside
  `cnor_text_utf16_to_utf8` and the FAT directory mechanism, plus the native
  composition flags.
- The freestanding guarantee is now explicit in two places: the compositions
  forbid synthesized library calls, and the one place that needed a large copy
  uses the project's own byte mechanism.
- The x86 Multiboot composition received the same flag and was re-run.
- The DB2010 board stays unverified: its target needs a patched W810i QEMU
  executable, which a stock QEMU cannot replace.
- The signed-module ARM composition was not run: it needs the external
  Monocypher sources, which are not checked out in this environment.

## Verification

Measured in an Ubuntu 22.04 environment with the toolchain above:

- ARM Versatile, base composition: 17 markers in order, ending with
  `CNOR ARM: smoke OK`.
- ARM Versatile with a compiled Device Tree and VFS: 20 markers, including
  `CNOR ARM: DTB timer binding OK`, `CNOR ARM: VFS ELF file load OK` and
  `CNOR ARM: VFS user file ABI OK`.
- ARM Versatile with Device Tree, VFS and an independently formatted FAT16
  image: 21 markers, including `CNOR ARM: FAT16 ELF file load OK`.
- ARM Versatile with Device Tree, VFS, an independently formatted FAT32 image
  and a dynamic module: 23 markers, including
  `CNOR ARM: FAT32 LFN ELF file load OK`,
  `CNOR ARM: module code write protection OK` and
  `CNOR ARM: dynamic module load and unload OK`.
- The x86 Multiboot smoke test of decision 0066 still passes with the new
  flag.
- The hosted suite passes 479 of 479 with MinGW GCC 15.2, and 479 of 479 under
  AddressSanitizer and UndefinedBehaviorSanitizer with GCC 13.3.
- The Meson build of decision 0067 passes 447 of 447 after the dependency was
  mirrored.

Every scenario above was run again on the tree that also contains the merged
native target primitive migration, so the results describe the current sources
and not only the tree in which the defects were found.

The documentation target could not be validated: no Doxygen executable is
installed. The changed functions keep their documentation blocks, and the new
dependency is declared in both build descriptions.
