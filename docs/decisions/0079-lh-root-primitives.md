# 0079 — Keep the simple LH primitives at the library root

The remaining public `lh/types/` directory is no longer a useful
semantic boundary after the separate numeric, size and address contracts
were introduced. Move the simple logical and null contracts to
`lh/bool.h` and `lh/null.h`, and the compiler ABI adapter to
`lh/compiler.h` and `lh/compiler/`. The obsolete public folder is removed.

Update the include paths and matching header guards. The existing public
type names, constants, ABI customization macro `LH_TYPES_ABI_HEADER`,
CMake targets and implementation remain unchanged. No umbrella or alias
header is added. The freestanding type test and header-only target still
verify the complete primitive contract.

All 59 independently copied LH tests passed in both CMake and Meson.
The independent no-standard-header build, 490 aggregate CTest cases,
456 Meson cases, format checks, Doxygen and 53 namespace markers passed.
Native x86, ARM Versatile and read-only NOR XIP smoke tests passed.
