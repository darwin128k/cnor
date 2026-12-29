# 0013 — Time slicing after acknowledged hardware interrupts

The round-robin policy and cooperative execution backend already work.
Timer-driven preemption adds a time-slice mechanism and a native interrupt
boundary without making the portable scheduler depend on a timer or PIC.

```text
 PIT hardware IRQ0
        |
 native saved interrupt frame
        |
 IRQ dispatcher -> timer listener -> PIC EOI
        |
 optional post-completion hook
        |
 independent quantum counter
        |
 suspended native IRQ frame on task stack
        |
 unchanged round-robin scheduler
        |
 another task / resumed frame -> IRET
```

The optional `cnor_quantum` target counts actual delivered timer events.
It reports expiration once, saturates at zero and is reset on the next
resume. It knows neither wall-clock time nor interrupt controllers.

The x86 PIC adapter provides an optional post-completion hook. It runs only
after the bound IRQ handler returns and the controller EOI has been sent.
The native preemption session uses that hook to account for the tick. On
expiration, it suspends the current task through the existing stack switch.
The full asynchronous general-register and CPU continuation frame remains
on the suspended task's stack. The scheduler sees the same resumable
execution result as a cooperative yield. When the task is selected again,
the suspended hook returns, the native IRQ entry restores registers, and
IRET restores the original instruction and interrupt flags.

Scheduler execution and context transitions keep IRQs masked. The native
preemptible task wrapper enables delivery only during task code and disables
it before return or voluntary suspension. This keeps unrelated scheduler
state out of the interruptible region. It also checks that the current task
and time slice belong to one serialized CPU. The standalone cooperative
backend does not enable interrupts or require a timer.

## Hardware experiment

An active PIT requests 100 Hz; a slice is two actual IRQ deliveries. Two
separate C tasks perform three rendezvous rounds. Each records its progress
and spins until its peer reaches the same round. Neither calls yield or a
blocking API: without preemption the first task cannot pass its first
rendezvous. Both must experience IRQ-driven suspensions and complete with
their stack-local counters intact. Both guarded stack pages are returned to
the allocator. The target checks that interrupts remain masked on the
scheduler stack, that both tasks terminate, and that the session and hook
are detached. It reports `CNOR: preemption OK` only after all checks pass.

A separate QEMU native interrupt trace recorded repeated vector 0x20
deliveries inside the busy task routine with two distinct task stack
addresses (in one run ESP = 0x0011EF80 and 0x0011FF80). This confirms
hardware interruption of task code, not simulation of scheduling decisions.

## Verification and limits

- 61 hosted tests pass, including five independent quantum cases.
- Ten consecutive Release QEMU boots and a separate Debug build/boot pass.
- Strict C99, Doxygen and clang-format pass; no unresolved Release ELF symbols.
- The base kernel still builds without scheduler or quantum components.

This is single-CPU supervisor-mode preemption in the flat address space.
The target compiles without hardware floating-point, MMX or SSE use because
that state is not saved by the IRQ frame. Blocking/wakeup, priority,
preemption-safe kernel synchronization, user stacks, per-task address spaces,
SMP and FPU context switching remain unimplemented. Stack canaries detect
some overflows in tests; they are not guard pages.
