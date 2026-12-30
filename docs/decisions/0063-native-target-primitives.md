# 0063 — Complete native target primitive migration

The native x86 Multiboot, ARM Versatile and DB2010 compositions, shared
QEMU mechanisms, separately linked user executable and separately linked
native module fixtures now use foundation's numeric, size, address,
logical and null contracts. Their native targets explicitly consume
`cnor_types` and compile with standard include paths disabled.

This completes the migration of all CNOR-authored native and portable
C code. The optional external Monocypher implementation is unchanged
and its bridge continues to include the upstream header. Hosted tests
and the host-only envelope generator retain their independent standard
C types and host interfaces. The envelope generator is compiled by a
host compiler as a separate build artifact; it does not enter any kernel
or module binary. Neither the wire formats nor any C/assembly calling
convention changes.

Linux CI now explicitly builds every unsigned x86 and ARM native smoke
profile with `-nostdinc` including the selected portable dependencies.
The ARM build retains the toolchain's ARM926 CPU, ARM mode and soft-float
flags. Signed profiles continue to isolate the external cryptography
implementation while the kernel and separate native payload targets
compile with `-nostdinc`.

## Verification

- All 57 native target C implementation files produced identical
  optimized assembly before and after the migration, across 322
  distinct source/configuration comparisons using the actual
  x86-32 and ARM926 native compile options. The separately linked user
  and module payloads were included. The host envelope tool is unchanged.
- 436 aggregate hosted tests, 32 standalone platform tests and 432
  ordinary tests under AddressSanitizer and UndefinedBehaviorSanitizer
  passed. The independent FAT media, host W^X and RFC 8032 verifier tests
  passed.
- x86 and ARM926 headless boot, VFS, FAT16, FAT32 unsigned dynamic module
  and FAT32 signed native module profiles passed. ARM additionally passed
  the static board clock description without DTB. Every unsigned profile
  was compiled with standard include paths disabled project-wide; signed
  profiles prove the two separately signed modules and the native code
  protection checks.
- Minimal core builds only its previous six archives.
  Optional Doxygen generation and clang-format 19.1.7 checks passed.
- DB2010/W810i card, LCD and keypad user-service profiles passed with and
  without optional signed modules. The non-signed profile was built
  entirely with standard include paths disabled: 6381 sectors read and
  6390 card commands. The signed profile read 6646 sectors with 6656 card
  commands. Both performed zero writes, left the card image unchanged,
  received two keypad interrupts and 18 column reads, and matched all
  38720 panel pixels. No physical phone was flashed.
