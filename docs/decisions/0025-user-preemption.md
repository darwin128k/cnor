# 0025 — Timer-driven user preemption

## Decision

Use the existing task scheduler and quantum rather than a second process
scheduler. The optional process-preempt composition binds an interrupt
decision callback to a copy of the prepared image. Only images with an
explicit policy enable normal user IRQ delivery. Each delivered timer IRQ
accounts for one logical tick, and each scheduled interval resets its budget.
The portable process only sees a decision to suspend.

```text
 user frame + private root
           |
      timer interrupt (trusted IRQ stack)
           |
    native delivery + acknowledgment
           |
    process interrupt policy -> shared quantum
           |
       save user context, restore supervisor
           |
    restore earlier address space -> same scheduler
```

The x86 ring-three interrupt frame uses the TSS-selected kernel stack.
ARM saves r0–r12, PC, SPSR and the user SP/LR on its banked IRQ stack.
After a time slice expires, copy registers into the image's exclusive
continuation and discard the temporary interrupt frame before returning
to the scheduler. Restore the exact captured PC and flags on resumption.
The native user-origin dispatch path deliberately bypasses the supervisor
post-acknowledgment stack-switch hook; shared IRQ stacks must never be
suspended. Normal kernel IRQ behavior is unchanged. All scheduler and
syscall transitions remain IRQ-masked. The ARM target maps only the
required interrupt-controller and timer MMIO as supervisor-only in each
process root. No hardware addresses enter the portable mechanism.

## Verification

A common fixture starts two distinct private user stacks and data pages,
with one explicitly shared writable rendezvous page. A announces phase one,
waits for B, announces phase two and waits for B again. B announces phase
one, waits for A's phase two and then finishes. There are no system calls
in either rendezvous loop. Both must record at least one timer-driven
preemption and exit successfully, verify private registers and stack words,
and leave the scheduler's previous address space restored. The earlier
blocking IPC and protection probes remain active. A hosted mock verifies
the two-tick budget, masked suspension disposition, budget reset and exit.

## Limits

This is serialized, single-CPU integer execution on the two existing test
platforms. The x86 backend assumes the flat user data-segment model; it does
not manage floating-point/SIMD state. General exception handling, arbitrary
untrusted image loading, process cancellation, resource reclamation policy,
SMP and asynchronous user pointer copies remain future work.

## Observed results

- 116/116 hosted C99 tests passed.
- Five Release boots and one Debug boot on each target passed every marker.
- Additional traced Release boots completed with the expected exit status.
  Each trace contains six timer interrupts from user mode: x86 vector 0x20
  at CPL3 and ARM QEMU IRQ exception from EL0, followed by resumption at user PCs.
- The independent core build, Doxygen and clang-format checks passed;
  both ELF images link without undefined symbols.
