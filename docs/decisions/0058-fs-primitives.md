# 0058 — Native primitives throughout the filesystem project

The independent filesystem project now uses foundation's numeric, size,
logical and null contracts throughout its public interfaces, mechanisms
and storage adapters. This includes the block and byte operations,
filesystem path contract, VFS, RAM disk, extent, MBR, Memory Stick PRO,
FAT16, FAT32 and the optional FAT overwrite provider. No FS production
file includes standard headers.

Each selectable library explicitly depends on the header-only
`cnor_types` contract. The filesystem project does not depend on core,
device, runtime, system or a hardware platform. The small path library
still has no compiled dependency. The types keep the same underlying ABI
as the preceding declarations, so other projects can consume them
without a representation or calling convention change. Consumers still
using standard names include their own standard headers explicitly;
hosted filesystem tests retain their standard types as an independent
comparison. There is no global types umbrella.

The migration changes no filesystem format, path policy, block protocol,
allocation, mount or file lifetime semantics. FAT overwrite still requires
trusted, clean and independently checked exclusive media, and can only
overwrite existing file data within its existing length. Memory Stick
PRO remains read-only. The Linux CI job now builds the standalone FS
with standard include paths disabled, independently of core.

## Verification

- Strict freestanding C99 builds without standard include paths on
  host GCC, x86-32 GCC and ARM926: 18 archives each. All 46 individual
  FS headers compiled independently with the same restriction.
- All 18 filesystem implementation files produced identical optimized
  host GCC assembly before and after the migration (`-O2 -ffreestanding`).
- Clang syntax-checked all FS implementation files with standard include
  paths disabled for Windows i686, x86-64 and AArch64 using the explicit
  MSVC ABI adapter, and macOS x86-64 and arm64. These are compiler checks,
  not native Windows or macOS execution.
- 436 aggregate hosted tests and 79 standalone FS tests (including two
  independently formatted, overwritten, and independently checked FAT
  images) passed.
- 432 ordinary hosted tests under AddressSanitizer and
  UndefinedBehaviorSanitizer passed.
- x86 and ARM926 FAT16 unsigned and FAT32 signed native QEMU profiles
  passed. The W810i/DB2010 signed Memory Stick, LCD and keypad
  user-service profile passed: 6646 sectors read, 6656 card commands,
  zero writes, unchanged card image, two keypad interrupts and all
  38720 panel pixels equal. No physical phone was flashed.
- Minimal root core build still produced only its previous six archives.
  Optional Doxygen generation and clang-format 19.1.7 checks passed.
