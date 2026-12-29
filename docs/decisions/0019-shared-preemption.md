# 0019 — Shared timed preemption on ARM and x86

Preemption policy is independent of CPU register layout, interrupt
controller and native interrupt masking instructions. The previous x86
preemption implementation is now a standalone `cnor_preempt` component
used by both architectures, not a second copy for ARM.

```text
        actual hardware timer
                 |
       native IRQ entry / frame
                 |
      handler -> controller EOI
                 |
           post-IRQ hook
                 |
       same preempt / quantum
                 |
        same stackful lifecycle
                 |
       same round-robin scheduler
                 |
       native context restore
```

The normal interrupt mask is a small explicit backend contract
(enable, disable, enabled). The session passes it to the shared task
execution wrapper, which keeps scheduler transitions masked, enables
delivery inside task code, and counts actual post-acknowledgment timer
notifications. On quantum expiration the current native frame is
suspended through the shared stackful execution mechanism. Native
preemption, wait and signal controls all use the same mask interface.
The previous x86-only task-policy structures are removed. A hook
attempting preemption with IRQs enabled latches failure rather than
switching with an unprotected scheduler state.

## ARM native interrupt boundary

ARM926 uses banked IRQ SP/LR, unlike the x86 interrupt gate. The ARM
entry accepts interrupted supervisor-mode code only. It saves the
interrupted general registers, corrected return PC and SPSR on the
temporary IRQ stack. With IRQ/FIQ masked, it switches back to SVC,
copies the complete continuation to the interrupted task's own stack,
and frees the temporary IRQ stack. The original SVC LR is also retained.
The frame is kept independently of the aligned AAPCS C call stack.

The PL190 bridge acknowledges the selected IRQ after the SP804 handler
and portable timer listener return. Its optional post-completion hook can
then suspend the SVC task stack, without leaving a live frame on the
shared IRQ stack. When the task is resumed, the entry restores the
saved SVC LR and SP, switches to IRQ mode, restores SPSR and returns to
the interrupted PC with the original CPSR. It does not expose a native
exception frame to the portable scheduler. FIQ, user-mode entry,
nested IRQ delivery and arbitrary privilege transitions remain outside
this first adapter.

## Common verification

Both targets now run the exact same non-yielding rendezvous probe in
`targets/qemu/preempt.c`. Two C tasks busy-wait for peer progress
and cannot complete unless the real timer preempts each. The same
portable quantum, stack lifecycle, and round-robin policy run on both
CPUs. The test verifies independent stack addresses, local state,
actual suspensions of both tasks, terminal completion, and restored
scheduler interrupt masking. ARM prints `CNOR ARM: preemption OK`.
QEMU's ARM exception trace independently records repeated IRQ
exceptions and IRQ-to-SVC returns to the interrupted task routine.

92 hosted tests pass (four new shared preemption policy cases).
Five Release and one Debug QEMU boots pass on each architecture;
the previous x86 wait/wake and timed sleep markers remain green.
Doxygen, formatting, base build without optional task support, and
both undefined-symbol checks pass.

ARM event-wait and timed-sleep runtime probes are the next step.
This is still single-CPU supervisor-mode integer execution, not
user process isolation, full exception coverage or general SMP.
