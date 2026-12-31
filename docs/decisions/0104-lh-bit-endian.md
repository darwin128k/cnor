# 0104: Move LH byte-order encoding below bit

`components/binary` was the last component outside a semantic group, and its
name did not say what it does. It encodes and decodes 16-, 32- and 64-bit
integers in explicit byte order. It becomes `components/core/bit/endian`:

| Before | After |
| --- | --- |
| `lh/binary.h` | `lh/bit/endian.h` |
| `lh_binary` target | `lh_bit_endian` |
| `lh_binary_read_*`, `lh_binary_write_*` | `lh_bit_endian_read_*`, `lh_bit_endian_write_*` |

The original LH owns the same mechanism in `bit/endian`. The `read` and `write`
verbs stay. The component is independent of `lh_bit`: neither links the other,
and each exposes only its own header.

Access remains unaligned and byte by byte, independent of the host byte order.
Results do not change. All CNOR consumers are migrated; there are no aliases
for the previous names.

Verification: 496 CTest and 462 Meson cases on Windows x64, and a Clang build
without standard headers. In WSL, the component builds alone; the isolation
check, all x86 and ARM Versatile QEMU profiles and the NOR XIP check pass;
DB2010 builds; Doxygen reports no warnings.
