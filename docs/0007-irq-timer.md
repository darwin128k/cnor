# 0007 — Independent interrupt and timer contracts

The initial Multiboot target proved that the portable kernel entry can run on
virtual hardware. The next experiment proves event delivery without teaching
the kernel a particular interrupt controller or clock device.

```text
PIT -> PIC IRQ0 -> i386 interrupt gate
                      |
                native IRQ bridge
                      |
                cnor_irq_dispatch
                      |
           registered timer IRQ handler
                      |
                cnor_timer_notify
                      |
              independent listener
                      |
             QEMU smoke-test result
```

## Contracts

- `cnor_irq` owns registration, dispatch and completion ordering. Source
  identifiers are controller-local, not architecture vector numbers. The
  caller provides slots and synchronizes registration; the backend completes
  actual deliveries after the handler. Unbound valid deliveries are completed;
  invalid sources must be rejected.
- `cnor_timer` owns the lifecycle and delivers notifications to a listener.
  Its backend programs a requested frequency and stops interrupt delivery.
  Hardware may quantize the frequency. An event does not imply a precise
  elapsed duration; monotonic time and absolute deadlines are later contracts.
- Both compile as independent C99 targets with no hardware headers. A kernel
  consumer may omit either target entirely. The existing kernel entry and
  module lifecycle are unchanged.
- The x86 experiment installs its own minimal flat GDT and one IDT gate,
  remaps and masks the legacy PICs, programs PIT channel zero and waits for
  at least three delivered interrupts at a requested 100 Hz. The timer
  is an independently started/stopped module; IRQ0 forwards into the timer
  listener. The main path waits with STI/HLT/CLI, and the callback count
  is read with interrupts masked on this single CPU.

## Verification

- Strict C99 Release: 25/25 hosted tests, including five IRQ and five timer
  tests. Invalid registration, duplicate binding, unbound completion, shutdown,
  unsupported configuration and backend failure are checked.
- QEMU 10.0.13: actual IRQ0 delivery, registered callback, completion and
  success exit 33. UART emits both `CNOR: kernel entry OK` and
  `CNOR: timer IRQ OK`.
- Doxygen 1.9.8 and clang-format 19.1.7 checks pass. The freestanding
  executable has no unresolved symbols.

## Limits

This is a QEMU single-CPU PC experiment, not yet a complete interrupt system.
Only PIT IRQ0 has a gate; exceptions, other IRQs, APIC, SMP, privilege changes,
interrupt-safe scheduling, precise timekeeping and real-hardware tests are
not implemented. Other controller deliveries must remain masked. No filesystem,
graphics, allocator or OS service is needed to exercise these contracts.

Repeated the QEMU smoke test five consecutive times: 5/5 successful.
A separate configuration with testing and the x86 target disabled builds
only the boot, module and kernel libraries; neither IRQ nor timer is required.
