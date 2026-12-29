# 0006 — First real kernel entry: Multiboot v1

The first target is a 32-bit PC under QEMU. The existing portable kernel
entry and module lifecycle are used without platform-specific changes.
Multiboot is an external adapter, not an architectural requirement.

```text
QEMU PC / Multiboot v1 loader
             |
   entry.S: stack, interrupts off
             |
   multiboot/handoff.c
   multiboot/memory.c (decode, sort, validate)
             |
       cnor_boot_info_t
             |
       cnor_kernel_enter
             |
        module lifecycle
             |
       diagnostic module
             |
       console writer contract
             |
       x86 UART backend
             |
   serial output / smoke-test exit device
```

The boot adapter follows [Multiboot Specification 0.6.96](https://courses.cs.washington.edu/courses/cse451/25wi/documentation/multiboot.pdf).
It accepts variable-length memory records, sorts disjoint ranges, rejects
truncated and overlapping records and reserves unknown region types.
Only the target composition makes the QEMU-specific success/exit decisions.
Serial output is an optional callback contract, not part of kernel entry.

## Verification

- GCC 14.2 strict C99 Release: 15/15 hosted tests (nine existing contract
  tests and six adapter tests).
- Freestanding i386 ELF: statically linked, no unresolved symbols, Multiboot
  header at file offset 0x1000.
- QEMU 10.0.13: actual execution emitted `CNOR: kernel entry OK` from the
  module invoked by CNOR and exited with expected smoke-test status 33.
- clang-format 19.1.7 dry run passed.
- Doxygen 1.9.8 generation passed with warnings as errors.
- CI includes hosted builds, formatter, documentation and the real QEMU boot.

## Reproduce

On Linux with GNU C, GNU assembler/linker and QEMU:

```sh
cmake -S . -B build-x86 -DCNOR_BUILD_X86_MULTIBOOT=ON -DBUILD_TESTING=OFF
cmake --build build-x86
python3 tools/check-multiboot.py build-x86/targets/x86/multiboot/cnor_x86_multiboot.elf
```

The QEMU debug-exit device is only a smoke-test mechanism. No graphics, FS or
scheduler is required. Interrupts remain disabled. The physical memory map is
not an allocator's free-list: kernel/loader reservations and ownership must be
established before memory allocation. No claims are made about running on real
PC hardware, UEFI or other processors yet.
