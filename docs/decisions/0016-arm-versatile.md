# 0016 — First second-architecture port: ARM926 Versatile/PB

The existing CNOR contracts must work on a processor and board that
are not PC-compatible. The first independent target is QEMU Versatile/PB
with the ARM926EJ-S CPU (ARMv5TEJ). It is a useful staging board for future
older ARM embedded experiments; it is not a Sony Ericsson W810i model.

```text
 direct ELF loader               Multiboot v1
          |                            |
 ARM direct-load adapter          x86 adapter
          |                            |
          +------ same boot contract --+
                         |
                  same CNOR kernel
                         |
     same module / IRQ / timer / memory / deadline mechanisms
                         |
           +-------------+-------------+
           |                           |
 ARM PL190 / SP804 / PL011       x86 PIC / PIT / UART
```

All existing portable C implementations remain unchanged. The new external
boot adapter describes the explicitly configured 32 MiB RAM layout and
reserves low vectors, the linked image, both mode stacks and BSS.
It does not parse a firmware ATAG or FDT. The smoke-test loader loads
an ELF at 0x10000 and sets the CPU entry; the bootstrap masks IRQ/FIQ,
sets the supervisor stack, clears BSS and invokes the native vector
installation with a separate IRQ-mode stack. Native IRQ entry preserves
general registers and restores the interrupted CPU status. Other vectors
stop the CPU; full ARM exception handling is not implemented.

The [QEMU board documentation](https://www.qemu.org/docs/master/system/arm/versatile.html)
and [board device map](https://github.com/qemu/qemu/blob/master/hw/arm/versatilepb.c)
identify the emulated PL011 UART, PL190 controller and SP804 timer.
The [QEMU SP804 implementation](https://github.com/qemu/qemu/blob/master/hw/timer/arm_timer.c)
provides the timer model. Device register access is isolated in hardware
adapters. The target uses the same portable IRQ dispatcher, timer
notifications, physical page allocator and logical deadline queue as x86.

## Hardware verification

The ARM target enters CNOR through the module lifecycle, writes a diagnostic
on UART, allocates a page from the normalized map, writes and reads actual
ARM guest RAM and verifies release/reuse. The SP804 delivers IRQs through
PL190. The same timer and deadline components receive three notifications,
then the target writes its success message and exits through QEMU-only
semihosting. The QEMU native trace independently recorded three IRQ
exceptions.

```text
CNOR ARM: kernel entry OK
CNOR ARM: physical memory OK
CNOR ARM: timer IRQ and deadline OK
CNOR ARM: smoke OK
```

To reproduce with GNU ARM bare-metal tools and QEMU:

```sh
cmake -S . -B build-arm -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/arm926.cmake \
  -DCNOR_BUILD_ARM_VERSATILE=ON -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-arm
python3 tools/check-versatile.py build-arm/targets/arm/versatile/cnor_arm_versatile.elf
```

The cross build links compiler-provided arithmetic helpers from libgcc,
not hosted libc. The ELF reports ARMv5TEJ and no undefined symbols.

84 hosted tests pass (three new direct-load map cases); five Release ARM
boots and one Debug ARM boot pass. The previous x86 smoke and default base
build still pass, along with Doxygen and formatting. The other portable
targets (virtual mappings, exceptions, scheduler, quantum and task sleep)
all compile for ARM but their native runtime adapters are not yet ported.
The ARM target has no mandatory MMU, graphics, FS or scheduler.

Next, validate more ARM native backends and eventually a W810i board model.
A new UI must be a separate optional component, not a dependency of the
kernel. A real device and its original firmware are not used in this test.
