# 0060 — Native primitives throughout the runtime project

The runtime project uses foundation's numeric, size, address, logical and
null contracts in its module lifecycle, image parsing and authentication,
code arenas, dependency resolution and device catalog. Each independently
selectable library declares its own dependency on the header-only
`cnor_types` target. Runtime still depends only on the necessary core,
device and foundation parts. No filesystem or platform is required.

The optional Ed25519 adapter also exposes CNOR types in its public
contract. The pinned external Monocypher implementation is unchanged
and retains its own standard-header dependencies; it is not part of the
default runtime build. The native compiler memset shim uses the exact
CNOR size type, and its target declares that dependency explicitly.
No cryptographic algorithm, key policy, signature format or module
loading behavior changes. Unmigrated consumers explicitly include the
standard headers they still need; hosted tests keep their independent
standard-type references.

Linux CI now builds the independent default runtime project with the
compiler's standard include paths disabled.

## Verification

- Strict freestanding C99 builds with no standard include paths on
  host GCC, x86-32 GCC and ARM926: 20 archives in each case.
  All 29 runtime and optional adapter public headers compile individually
  without standard include paths.
- All ten runtime C implementation files, including the two optional
  adapter files, produce identical optimized host GCC assembly before
  and after migration (`-O2 -ffreestanding`). The external header is
  available only for the Ed25519 adapter comparison.
- Clang syntax-checked the portable runtime and native memset shim for
  Windows i686, x86-64 and AArch64 using the explicit MSVC ABI adapter,
  and macOS x86-64 and arm64 without standard include paths. These
  checks are not native execution on Windows or macOS.
- 436 aggregate hosted tests, 35 standalone runtime tests and 432
  ordinary tests under AddressSanitizer and UndefinedBehaviorSanitizer
  passed, including the independently generated FAT media in the
  aggregate suite and the RFC 8032 verifier check.
- Headless, FAT16 unsigned and FAT32 signed native x86 and ARM926
  smoke profiles passed, including simultaneous signed modules.
  The minimal core still builds only its previous six archives.
- Optional Doxygen generation and clang-format 19.1.7 checks passed.
- DB2010/W810i signed card, LCD and keypad user-service profile passed:
  6646 sectors read, 6656 card commands, zero writes, unchanged card,
  two keypad interrupts, 18 column reads and all 38720 panel pixels
  matching. No physical phone was flashed.
