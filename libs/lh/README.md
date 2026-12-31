# LH

A freestanding C99 library of portable primitives and bounded helpers.
The library owns its types, compiler ABI adapter, byte and text operations,
checked arithmetic, checksum, memory views and pixel formats.
Each mechanism is a separate build target. No CNOR or hosted C library
dependency is required by the production targets.

Build and test this directory directly:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure

meson setup build-meson
meson compile -C build-meson
meson test -C build-meson
```

CMake 3.10 and strict C99 are the reference build. For a freestanding consumer,
disable hosted tests with `-DBUILD_TESTING=OFF` when configuring this directory,
or set `LH_BUILD_TESTS` to false before adding it as a CMake subdirectory.
A consumer can pass target-specific compiler switches via `LH_COMPILE_OPTIONS`.
The Meson option `lh_tests` controls its hosted tests.

Use the needed `lh_*` build targets and individual `lh/...` headers.
Fixed-width integers live in `lh/numeric/fixed/types.h` and
`lh/numeric/fixed/limits.h`; native sizes and addresses follow the same
pattern under `lh/size/` and `lh/addr/`. The logical and null contracts
are `lh/bool.h` and `lh/null.h`; the ABI adapter is `lh/compiler.h`
and `lh/compiler/`. Each limits header can be
included alone. Type headers retain compile-time ABI validation.

The independent header-only `lh_base_type` component provides generic
compile-time type properties through `lh/base/type.h`. Its only dependency
is `lh_compiler`, which reports native byte width. The
`lh_size`, `lh_addr` and `lh_numeric_fixed` components use those properties
to validate their ABI. `lh_bool`, `lh_null` and `lh_config` depend on nothing.

The independent header-only `lh_compiler` component owns compiler ABI
mapping and syntax; sized primitives declare a dependency on it.
`lh/compiler/type.h` identifies GCC, Clang (including clang-cl), MSVC or
an unrecognized compiler without inferring the target ABI. Individual headers
in `lh/compiler/attribute/` expose native declaration syntax. Check whether
an extension macro is defined before using it on an unrecognized compiler.
Thread-local syntax is not a guarantee of thread-local runtime support.
Project-specific attribute defaults are deliberately separate and have not
been introduced.

Compiler-owned definitions use the `LH_COMPILER_*` namespace. A custom
ABI adapter is selected with `LH_COMPILER_ABI_HEADER` and provides
`LH_COMPILER_ABI_*` type and limit macros.
