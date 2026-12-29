# 0011 — Synchronous exceptions are not hardware IRQs

A timer interrupt belongs to an external controller and is acknowledged
after delivery. A CPU exception belongs to an executing instruction and
requires an explicit continuation decision. CNOR keeps these two contracts
independent.

```text
             native descriptor table (GDT / IDT)
                    |                    |
               IRQ0 gate         #PF / #BP gates
                    |                    |
         controller dispatch     native frame decoder
                    |                    |
           handler + EOI       normalized exception event
                                         |
                                   exception policy
                                   STOP / RESUME
                                         |
                              halt or restore + IRET
```

The optional portable `cnor_exception` component receives a normalized event
containing kind, reason, access, continuation address, fault address and
privilege origin. It validates the event, prevents nested policy evaluation,
and permits continuation only when the policy explicitly returns RESUME.
Missing handlers, invalid events or invalid return values stop the delivery.
The callback must repair a retryable fault before requesting RESUME.
No native register frame, IRQ controller or memory allocator is required by
the portable contract.

On the first x86 target, the flat GDT and initially empty IDT now belong
to a shared native table adapter, not the timer adapter. IRQ0 and synchronous
exception gates install separately. The exception adapter saves registers,
decodes the page-fault error bits and CR2, and invokes the C policy on an
aligned stack. On success it discards the page-fault error word and uses
IRET to retry the instruction; for a breakpoint it returns to the saved
continuation. STOP halts the current CPU instead of resuming an unresolved
fault. No PIC EOI is issued for these exceptions.

## Hardware experiment

With legacy paging and CR0.WP active:

1. Read the unmapped alias at `0x40000040`. The real CPU raises #PF; the
   policy checks the precise address, absent translation and read access,
   installs a read-only mapping and resumes. The read instruction retries.
2. Write to the same alias. The CPU raises a protection #PF even in supervisor
   mode. The policy validates the reported write violation, replaces the
   mapping with a writable one and resumes. The store retries and the identity
   address shows the new data.
3. Execute an explicit breakpoint. The independent policy accepts the trap
   only at this phase and resumes to the next instruction.

QEMU's native exception trace independently recorded vector 14 with error
codes 0 and 3, CR2 = 0x40000040 in both cases, and vector 3. The target checks
the order, data, and final policy state, detaches the exception policy and
removes the alias before returning to physical addressing.

## Verification and limits

49 hosted tests pass (six new exception cases). Five consecutive smoke
boots report `CNOR: exceptions OK` and succeed. A separate QEMU trace confirms
the actual hardware exceptions, Doxygen and formatting pass, and the base
kernel builds without the exception component.

Only supervisor-mode page faults and breakpoints are implemented on this
target. The portable event can describe user origin, but the native entry
does not yet implement user stacks or privilege transitions. There are no
general CPU exception recovery, double-fault stack, demand paging, SMP or
process isolation mechanisms. Native table entries other than IRQ0, #PF
and #BP remain absent.
