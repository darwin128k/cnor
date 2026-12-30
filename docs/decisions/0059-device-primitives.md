# 0059 — Native primitives throughout the device project

The independent device project uses foundation's numeric, size, logical
and null contracts in its public declarations and implementation. Device
descriptors, resource and driver binding contracts, display and input
mechanisms, input wait and the protected user device interfaces no
longer include standard C headers.

Each selectable library and the existing device header-only interface
declare the CNOR primitive contract. Device keeps its existing dependency
direction: reusable resource, display and input mechanisms depend only
on the necessary foundation libraries, while protected user access and
waiting use the appropriate core mechanisms. Core itself does not
depend on device. No filesystem, runtime loader or hardware platform is
a dependency of device. The native driver and user program retain their
header-only dependencies instead of linking core or device implementation
objects. Unmigrated consumers explicitly include standard headers for
standard type names they still use. Hosted tests may continue to use
standard types as independent ABI references.

The migration changes no resource access policy, ownership, driver matching,
display calculations, input delivery, waiting or user ABI semantics. The
Linux CI job now builds the complete standalone device project without
standard include paths, including only its used core/foundation dependencies.

## Verification

- Strict freestanding C99 builds without standard include paths on
  host GCC, x86-32 GCC and ARM926: 19 archives in each case.
  All 38 individual public device headers compiled independently under
  the same restriction.
- All nine device implementation files produced identical optimized GCC
  host assembly before and after the migration (`-O2 -ffreestanding`).
- Clang syntax-checked every device source without standard headers for
  Windows i686, x86-64 and AArch64 using the explicit MSVC ABI adapter,
  and macOS x86-64 and arm64. These are compiler checks, not native
  Windows or macOS execution.
- 436 aggregate hosted tests, 37 standalone device tests and 432
  ordinary tests under AddressSanitizer and UndefinedBehaviorSanitizer
  passed. The two independent FAT media tests remain green.
- x86 and ARM926 native FAT16 unsigned and FAT32 signed module profiles
  passed. The minimal root core build still produced only its previous
  six archives.
- Optional Doxygen generation and clang-format 19.1.7 checks passed.
- Both x86 and ARM headless boot checks passed as well. The DB2010/W810i
  signed card, LCD and keypad user-service profile passed: 6646 sectors
  read, 6656 card commands, zero writes, unchanged card image, two keypad
  interrupts, 18 column reads and all 38720 panel pixels matching.
  No physical phone was flashed.
