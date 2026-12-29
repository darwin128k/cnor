# 0017 — CMake-only smoke-test orchestration

CNOR's freestanding C99 code never required an interpreter. The former
host-side QEMU runners have now been replaced by a single CMake script,
so developers also do not need a Python interpreter for these tests.

The smoke targets are separate, explicit, non-default build targets:

```sh
cmake --build build-x86 --target cnor_x86_smoke
cmake --build build-arm --target cnor_arm_smoke
```

QEMU is discovered only when a smoke target is invoked. To set a non-default
executable, configure `CNOR_QEMU_X86_EXECUTABLE` or
`CNOR_QEMU_ARM_EXECUTABLE`. The common runner checks the actual process exit,
the ordered serial markers, and a bounded timeout. An ordinary kernel
build does not need QEMU.

The formatting check can also be run through CMake:

```sh
cmake -P tools/check-format.cmake
```

It requires the agreed clang-format 19.1.7 executable, optionally selected
with `CNOR_CLANG_FORMAT`. CI installs the native formatter from the
[Ubuntu 26.04 package](https://packages.ubuntu.com/en/resolute/clang-format-19)
and no longer invokes a Python package manager.

Both x86 and ARM smoke targets have been exercised with explicit QEMU
paths and with program discovery. Negative verification rejects an empty
successful ARM process and an incorrect x86 exit status. Formatting, all
84 hosted tests and the optional Doxygen target still pass. This is a
build-tooling change only: no kernel interfaces or native mechanisms change.
