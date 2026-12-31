# 0103: Name the LH CRC-32 component by its hash family

`components/checksum/crc32` becomes `components/hash/crc32`:

| Before | After |
| --- | --- |
| `lh/checksum/crc32.h` | `lh/hash/crc32.h` |
| `lh_checksum_crc32` target | `lh_hash_crc32` |
| `lh_checksum_crc32_*`, `LH_CHECKSUM_CRC32_*` | `lh_hash_crc32_*`, `LH_HASH_CRC32_*` |

The original LH groups CRC, Adler and FNV under `hash`. The shorter name also
fits later non-cryptographic hashes that are not checksums. Each algorithm
remains its own component, and there is no combined `lh_hash` target.
Cryptographic digests do not belong to this family.

The algorithm, polynomial and results do not change. The GPT reader is the
only consumer. There are no aliases for the previous names.

Verification: 496 CTest and 462 Meson cases on Windows x64, and a Clang build
without standard headers. In WSL, the component builds alone; the isolation
check, all x86 and ARM Versatile QEMU profiles and the NOR XIP check pass;
DB2010 builds; Doxygen reports no warnings.
