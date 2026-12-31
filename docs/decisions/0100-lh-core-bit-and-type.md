# 0100: Move LH bit and type into the transparent core

`components/base/type` and `components/core` were two names for the same
foundational layer. `components/bit/ops` was the only component below an
otherwise empty `bit` directory, and `ops` described nothing that `bit`
did not already say. Both components now sit beside the other primitives:

| Before | After |
| --- | --- |
| `components/base/type`, `lh_base_type` | `components/core/type`, `lh_type` |
| `lh/base/type.h`, `LH_BASE_TYPE_*` | `lh/type.h`, `LH_TYPE_*` |
| `components/bit/ops`, `lh_bit_ops` | `components/core/bit`, `lh_bit` |
| `lh/bit/ops.h`, `lh_bit_ops_*` | `lh/bit.h`, `lh_bit_*` |

The original LH also keeps `bit` in its core and names its operations
without `ops`. There are no aliases for the previous names. `lh_type` was
used only by the LH primitives, and `lh_bit` had no consumers.

Boundaries do not change. `lh_type` still depends only on the compiler
adapter. `lh_bit` still consumes the native expressions of `lh_math_bit`
privately, and that component remains separate. Later bit mechanisms such
as rotation and scanning can own their own components below `core/bit`.

This supersedes the names in decisions 0091 and 0092, and the statement in
0098 that `components/base/type` stays.

Verification: 496 CTest and 462 Meson cases on Windows x64, and a Clang build
of the portable projects without standard headers. In WSL, every project and
both moved components build alone; the isolation check, all x86 and ARM
Versatile QEMU profiles and the NOR XIP check pass; DB2010 builds; Doxygen
reports no warnings.
