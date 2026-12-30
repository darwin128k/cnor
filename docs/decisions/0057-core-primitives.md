# 0057 — Native primitives throughout the portable core

The core now uses foundation's individually declared numeric, size, address,
logical and null contracts in its public declarations and implementation.
No standard C header is included by core production code. The underlying
compiler types are those selected and validated in Decision 0056, not
new representations, so existing native callback types, structure layouts
and binary calling conventions remain compatible. The core mechanisms and
their resource ownership, permissions and scheduling rules are unchanged.

Each independently selectable core target declares the header-only
`cnor_types` dependency. Core has no dependency on a filesystem, device,
runtime loader, board or hosted library. Consumers that still use standard
C type names explicitly include the corresponding standard headers instead
of relying on core to include them. Hosted tests may continue to use standard
types as an independent comparison. The separately linked native user ELF
now consumes the existing core and device header-only targets instead of
manually listing their include directories; no kernel or driver object is
linked into that executable.

The Linux CI job builds the complete standalone core with standard include
paths disabled. A normal minimal root build still requires just six static
archives (boot, kernel, math, memory map, module and pixel). The standalone
core and its used foundation libraries are independently buildable on
host GCC, GCC x86-32 and ARM926 with `-nostdinc` (35 archives per
configuration). All 137 public core headers were also compiled separately
under strict freestanding C99 with standard include paths disabled.
Clang syntax-checked all core implementation files without standard
headers for Windows i686, x86-64 and AArch64 using the explicit MSVC
ABI adapter, and macOS x86-64 and arm64. These are compiler checks,
not native Windows or macOS execution.

The other subprojects are not yet standard-header-free; their migration
remains independent. No extra umbrella header or standard-name aliases
were introduced.

## Verification

- All 29 core implementation files produce identical optimized GCC host
  assembly before and after the migration, at `-O2 -ffreestanding`.
- 436 aggregate hosted tests, 133 standalone core tests and 432 ordinary
  tests under AddressSanitizer and UndefinedBehaviorSanitizer passed.
- Native x86 and Versatile ARM926 headless, FAT16 unsigned and FAT32 signed
  module boot profiles passed. The separate user executable and native
  modules continue to link independently.
- The DB2010/W810i model passed the signed card, LCD and keypad user
  service profile: 6646 sectors read, 6656 card commands, zero writes and
  unchanged card image, two keypad interrupts and all 38720 panel pixels
  equal to the expected image. No physical phone was flashed.
- Optional Doxygen generation and clang-format 19.1.7 checks passed.
