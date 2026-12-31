# 0099: Give every LH primitive its own component

`lh_core` still exported all primitive contracts together, so a component
that needed only a logical type also saw addresses and sizes. Replace it
with header-only components inside the transparent `components/core` folder:

- `lh_bool`, `lh_null` and `lh_config` depend on nothing.
- `lh_size` and `lh_numeric_fixed` depend on the compiler adapter and the
  generic type properties.
- `lh_addr` additionally depends on `lh_numeric_fixed` and owns the
  `LH_POINTER_BITS` option and its compile probe.

The original LH groups `bool.h`, `null.h`, `size.h`, `addr.h` and `numeric/`
the same way under its transparent `core`.

Every consumer now declares the primitives reached by its own sources and
the CNOR headers they include. Separate include directories make a missing
declaration a compile error. There is no combined target, and `lh_core` is
removed without an alias. Header paths, types and constants do not change.

Tests move to their components and still compare every type with the hosted
ABI. Each component also compiles without standard headers. Probes that must
reject an incompatible ABI now first require the unmodified header to
compile, so a missing include path can no longer look like a rejection.
The isolation check verifies that `lh_size` does not expose `lh/bool.h`.

Verification: 493 CTest and 459 Meson cases on Windows x64, and a Clang build
of the portable projects without standard headers. In WSL, every project and
primitive component builds alone; all x86 and ARM Versatile QEMU profiles and
the NOR XIP check pass; DB2010 builds; Doxygen reports no warnings.
