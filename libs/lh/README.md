# LH

A freestanding C99 library of portable primitives and bounded helpers.
The library owns its types, compiler ABI adapter, byte and text operations,
checked arithmetic, checksum, memory views, pixel formats and ELF32 reader.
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
pattern under `lh/size/` and `lh/address/`. The logical and null contracts
are `lh/bool.h` and `lh/null.h`; the ABI adapter is `lh/compiler.h`
and `lh/compiler/`. Each limits header can be
included alone. Type headers retain compile-time ABI validation.
The hosted `lh_elf32_fixture` target is test support only.
