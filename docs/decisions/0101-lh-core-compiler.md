# 0101: Move the LH compiler adapter into the transparent core

`components/compiler` was the last foundational component outside
`components/core`, although every sized primitive there depends on it. It
moves to `components/core/compiler`, where the original LH also keeps it.

Only the folder changes. The core folder is transparent, so the
`lh_compiler` target, `lh/compiler.h`, `lh/compiler/...` and all symbols keep
their names. `lh_compiler` still depends on nothing, and project policy
stays outside it as decided in 0090.

Verification: 496 CTest and 462 Meson cases on Windows x64, and a Clang build
without standard headers. In WSL, `lh_compiler` builds alone; the isolation
check, all x86 and ARM Versatile QEMU profiles and the NOR XIP check pass;
DB2010 builds; Doxygen reports no warnings.
