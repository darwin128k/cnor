# 0062 — Native primitives throughout platform adapters

All C boot, hardware and hardware-description adapters now use foundation's
numeric, size, address, logical and null contracts. This includes Multiboot,
Versatile and DB2010 handoff normalization, FDT parsing, x86 and ARM task,
process, exception and paging adapters, interrupt and timer controllers,
MMIO, I/O ports, serial output and the DB2010 keypad, LCD and Memory Stick
mechanisms. No adapter includes standard C library headers.

The seven independently selectable libraries in the platform project declare
their own `cnor_types` dependency. The three boot normalization targets are
registered independently of whether a native image or hosted tests are
enabled. Unselected native boot adapters remain excluded from the minimal
root build. Each native composition explicitly links the header-only types
target for its directly compiled hardware adapters. Remaining native
composition sources use explicit standard headers for names they still need;
hosted tests retain their independent standard-type expectations.

There are no hardware register, boot protocol, memory layout, IRQ timing
or device behavior changes. Assembly sources are unchanged. The portable
kernel still has no dependency on platform. Hosted tools and the optional
external Monocypher implementation remain separate from this migration.

Linux CI now builds the independent platform project with standard include
paths disabled and no native image. This exercises all seven independent
adapter libraries and only their required dependencies.

## Verification

- Standalone platform builds with standard include paths disabled on host
  GCC, x86-32 GCC and ARM926: 20 archives each, including all seven adapter
  libraries. All 63 adapter headers compile individually with no standard
  include paths using the appropriate compiler.
- All 30 adapter C implementation files produce identical optimized
  freestanding assembly before and after the migration, using x86-32 GCC,
  ARM926 GCC or host GCC as appropriate. All after-version compilations
  used `-nostdinc`.
- Clang syntax-checked the eight implementation files in the seven
  independently selectable adapter libraries without standard headers for
  Windows i686, x86-64 and AArch64 using the explicit MSVC ABI adapter,
  and macOS x86-64 and arm64. These are compiler checks, not native execution.
- 436 aggregate hosted tests, 32 standalone platform tests and 432 ordinary
  tests under AddressSanitizer and UndefinedBehaviorSanitizer passed.
  The independent FAT media, host W^X and RFC 8032 verifier tests passed.
- x86 and ARM926 headless boot checks, FAT16 unsigned and FAT32 signed module
  profiles passed, including simultaneous signed modules.
  The minimal core selection still builds only its previous six archives.
- Optional Doxygen generation and clang-format 19.1.7 checks passed.
- DB2010/W810i signed card, LCD and keypad user-service profile passed:
  6646 sectors read, 6656 card commands, zero writes, unchanged card image,
  two keypad interrupts, 18 column reads and all 38720 panel pixels matching.
  No physical phone was flashed.
