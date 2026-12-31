# 0097: Run the formatting and NOR XIP checks on more hosts

Two check scripts worked in CI but failed on developer machines for reasons
unrelated to the checked sources.

The formatting check passed every source to clang-format in one command.
That command exceeds the Windows limit of 32767 characters, so the check
failed without naming a file. It now runs in batches of 100 files. Every
batch runs before the check fails, so one invocation reports all errors.

The NOR XIP check used the short `-audio none` option, introduced in QEMU
7.1. It now reads the emulator version and passes the equivalent
`-audiodev none` to older releases. Newer releases keep the same command.

Verification: on Windows the formatting check with clang-format 19.1.7
accepts the repository and reports errors placed in separate batches.
The XIP check passes with QEMU 6.2.0 and 8.2.2, including rejection of the
deliberately corrupt NOR image.
