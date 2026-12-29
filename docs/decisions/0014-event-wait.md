# 0014 — Waiting tasks and sticky event notifications

A runnable task should not repeatedly poll for a condition that another
task or interrupt will eventually satisfy.

```text
   task wait(event)                    task / IRQ signal(event)
           |                                     |
     serialized transition                       |
           |                                     |
     pending token? ---- yes -> consume          |
           | no                                  |
     register WAITING -------------------------- wake one
           |                                     |
     suspend native stack                  mark READY
           |                                     |
          scheduler -- if all remaining wait --> idle boundary
```

The independent `cnor_event` component stores one sticky pending
notification. Multiple posts coalesce. A scheduler-associated event is
used only through the scheduler's wait and signal operations, with a
stable address and lifetime until all waits are resolved.

A wait first consumes an already pending notification. If none exists,
the scheduler records the current task's borrowed event and marks the
slot WAITING before the execution backend suspends it. A signal delivers
to one registered waiter in registration order, marks it READY and clears
its event reference; otherwise it preserves one pending notification.
A woken task is not called directly by the signal operation. The next
round-robin step selects it normally. A signal received after registration
but before the backend reports BLOCKED is not discarded.

The scheduler distinguishes no ready tasks with waiters (WAITING) from
all tasks terminal or no tasks registered (IDLE). If a backend reports
BLOCKED without a wait, or registers a wait but returns an incompatible
execution result, the scheduler fails that slot and removes its event
reference. This exposes incorrect compositions rather than silently
leaving a waiter stuck.

## Native boundary

Optional wait/signal task controls are enabled when the native preemptible
task is explicitly bound to its scheduler. The wait callback masks IRQs
across token consumption, wait registration and stack suspension; on
resumption it reenables them. Signal likewise masks scheduler mutation.
The native stack-switch mechanism now returns a BLOCKED result as well as
YIELDED; it must only resume a blocked stack after the scheduler authorizes
the wake. The independent cooperative stack switch and existing timer
preemption continue to use their existing contracts.

When all tasks are waiting, the target can stay on the scheduler stack
with IRQs masked until the `STI; HLT; CLI` boundary. The interrupt enable
shadow prevents a lost wake between enabling interrupts and halting. The
optional post-EOI hook performs the wake while IRQ delivery is masked.

## QEMU verification

1. A notification emitted before a task starts is consumed without blocking.
2. Task A blocks and Task B signals it. Task B then blocks on a separate event.
   Task A resumes at its original call site and returns.
3. No runnable task remains. The scheduler reports WAITING, not IDLE. It arms
   the IRQ wake and executes HLT. A real PIT IRQ signals the second event.
4. Task B resumes, local stack state is checked, and both stack pages are
   released. The scheduler reports IDLE and prints `CNOR: wait/wake OK`.

The wait experiment uses the timer's post-acknowledgment hook for the idle
wake; earlier tests in the same boot independently verify timed preemption.
A native QEMU trace confirms the final IRQ was delivered at the continuation
immediately after the HLT instruction.

69 hosted tests pass (eight new token/wait cases, including early delivery,
multiple waiters, wake-before-return, and invalid backend results).
Ten Release boots and one Debug boot pass, with Doxygen, clang-format and
freestanding link checks. The base kernel remains independent of event and
scheduler targets.

This is single-CPU serialized notification, not a counted semaphore,
condition variable, cancellation API or timed wait queue. It assumes events
belong to one scheduler and that wait registration/suspension and signal
are serialized. SMP-safe atomic operations and locking remain separate work.
