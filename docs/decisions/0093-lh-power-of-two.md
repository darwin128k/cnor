# 0093: Share positive power-of-two validation

Introduce `lh_math_pow2`, independently selectable with public
`lh/math/pow2.h`. Its three predicates cover unsigned 32-bit and 64-bit
words and native sizes without narrowing. They reject zero and implement
the single-set-bit test through the private `lh_math_bit` dependency.
The public contract requires only primitive LH types.

Replace twelve duplicated predicates in checked math, ELF32, virtual
memory, process loading, executable mapping, module image parsing,
module resolution, RAM disk and ext2 superblock validation.
Every caller declares the exact dependency privately. Preserve all
remaining address, extent, protocol, permission and alignment checks.
No public signatures, data layouts, hardware masks, boot protocols or
flash contents change. ELF alignment zero and one retain their original
special meaning.

The standalone predicate tests check every representable power and its
non-power neighbors across all three types, including zero and maximum.
Negative consumer probes verify that math/pow2 and math/bit do not leak
through private dependency links.

Verification: 495 aggregate CTest cases, 461 Meson cases, 64 standalone
LH cases, independent core/fs/dev/runtime builds and tests, standalone
pow2, GCC/Clang strict C99 without standard headers, UBSan, Doxygen,
formatting and namespace checks. The x86 Multiboot ELF with VFS and
unsigned dynamic module links without libc; all portable libraries
cross-compile for ARM926 without standard headers. QEMU execution and
the existing signed and NOR-XIP compositions remain CI checks.
