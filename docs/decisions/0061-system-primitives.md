# 0061 — Native primitives throughout the system project

The system project owns optional bridges between the kernel, runtime and
filesystem. Process loading from files, protected user file access, module
image reading, signed image loading and file-backed driver selection now
use the numeric, size, logical and null contracts from foundation.

Each of the six independently selectable libraries declares its dependency
on `cnor_types`. The bridge boundaries and their other dependencies stay the
same: core never needs a filesystem, the runtime can load from an abstract
source, and the filesystem does not depend on the kernel. No platform is
required by the system project. The migration does not change file access
policy, process isolation, module authentication or resource ownership.
Unmigrated platform consumers explicitly include their remaining standard
types; hosted tests retain standard types as independent ABI references.

With this decision, all six portable projects compile without standard
include paths, individually and in one root selection. The optional
external Monocypher implementation still uses its own standard headers.
The platform and hosted tooling remain separate; this is not a claim that
every optional host tool can run without the host's runtime. Linux CI now
checks the standalone system project and the combined six-project build
with `-nostdinc`.

## Verification

- Standalone system builds in strict freestanding C99 with standard include
  paths disabled on host GCC, x86-32 GCC and ARM926: 35 archives each.
  All 11 public system headers compile individually under this restriction.
  The combined six-project selection also builds without standard include
  paths on all three targets, producing 72 independent archives each.
- All six system implementation files produce identical optimized host
  GCC assembly before and after the migration (`-O2 -ffreestanding`).
- Clang syntax-checked all six implementation files without standard
  include paths for Windows i686, x86-64 and AArch64 using the explicit MSVC
  ABI adapter, and macOS x86-64 and arm64. These are compiler checks, not
  execution on those operating systems.
- 436 aggregate hosted tests, 69 standalone system tests and 432 ordinary
  tests under AddressSanitizer and UndefinedBehaviorSanitizer passed.
  The independent FAT media, host W^X and RFC 8032 verifier tests passed.
- x86 and ARM926 headless boot checks, FAT16 unsigned and FAT32 signed
  module profiles passed, including simultaneous signed modules.
  The minimal core selection still builds only its previous six archives.
- Optional Doxygen generation and clang-format 19.1.7 checks passed.
- DB2010/W810i signed card, LCD and keypad user-service profile passed:
  6646 sectors read, 6656 card commands, zero writes, unchanged card image,
  two keypad interrupts, 18 column reads and all 38720 panel pixels matching.
  No physical phone was flashed.
