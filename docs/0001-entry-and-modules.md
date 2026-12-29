# 0001 — Entry and module contracts

Status: first experimental implementation.

## Boundaries

The boot adapter is outside the portable core. It prepares the processor state,
normalizes memory ranges (sorted, non-overlapping), and supplies a native C
handoff. Memory and framebuffer addresses are physical descriptions, not
dereferenceable host pointers. The adapter retains the handoff and descriptors
until shutdown. Framebuffer presence is optional; the core does not touch it.

```text
external adapter -> cnor_boot_info -> cnor_kernel_enter
                                           |
                                    cnor_modules_start
                                           |
                                   module descriptors
```

The module contract is identical for built-in descriptors and future descriptors
produced by a loader. The current mechanism only handles descriptors already
available to the caller, not binary loading or ABI compatibility across
compilers/architectures. No file system, UI, scheduler or allocator is required.

The caller supplies the module list and storage for the activation order.
Required dependencies must be included, and missing requirements or dependency
cycles fail explicitly. Modules are initialized in dependency order and stopped
in reverse order; a failing start callback must clean up its own partial state.
A module may be absent without preventing entry, provided no included module
requires it. Optional services will later get explicit discovery contracts.

## Verification

A hosted test program exercises the same C core compiled with -ffreestanding
on GCC. It is not a QEMU boot, and the boot contract is not yet a
stable public binary ABI. The next experiment will supply a real external
adapter and execute this entry point on a selected machine.

Local result: GCC 14.2, CMake Release, nine of nine tests passed. The core
archive has no external libc dependencies (only references between CNOR
objects). A hosted CI matrix is included for Linux, macOS and Windows.
