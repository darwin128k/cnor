# 0012 — Cooperative scheduling and execution contexts

Scheduling policy does not need to understand CPU registers, stacks,
interrupt frames or even whether a task is represented as native code.

```text
      bounded task registrations
                  |
        round-robin scheduler
                  |
           resume callback
                  |
           execution backend
          /                 \
  caller stack             task stack
          \                 /
      yield / return / failure
```

The optional C99 `cnor_scheduler` target selects the next ready slot,
marks it running, invokes the task's resume callback, and classifies its
result. A yielded task becomes ready again; completion or failure makes it
terminal. The next selection skips terminal slots. Registration storage
is caller-owned; duplicate bindings, exhaustion and mutations while running
are rejected. One step runs exactly one task interval. There is no implicit
timer or hardware dependency in the scheduler. A failure is reported without
discarding other ready tasks.

Stackful task code receives a portable yield callback and an opaque context.
It can yield from an ordinary C call and later return from that same call.
An entry which returns ends the task; a terminal context cannot be resumed.

## First native backend

The i386 backend saves the caller's ESP, EBP, EBX, ESI and EDI at the
ordinary C ABI boundary and restores the selected context's saved stack.
The initial frame transfers control to a small assembly trampoline which
calls the portable entry with a correctly aligned stack. Caller-saved
registers follow normal C ABI conventions. Both stacks remain readable in
one address space. The caller supplies stack storage, masks IRQs and
serializes execution. No hosted threading or heap service is required.

This is cooperative, not preemptive: tasks voluntarily yield. It does not
save an asynchronous interrupt frame, floating-point/vector state, or
switch privilege levels or address spaces.

## QEMU proof

After the memory and exception probes, the target allocates two distinct
physical pages as task stacks. Both C tasks execute three intervals, yielding
between them. The scheduler records the exact order A, B, A, B, A, B.
Each task verifies that its local counter is on its own stack and that it
survives resumption. After both return, the scheduler reports idle; both
stack-bottom canaries remain intact, both registrations are complete, and
the physical pages are released. The UART reports `CNOR: tasks OK`.

## Verification

- 56 hosted tests pass, including seven scheduler cases.
- Five consecutive Release QEMU boots and a separate Debug build/boot pass.
- Doxygen and clang-format pass; no unresolved symbols in the Release ELF.
- The base kernel builds without the optional scheduler.

Preemption, blocking/wakeup queues, per-task address spaces, protected
user mode, stack overflow recovery and general context switching remain
separate future mechanisms. The stack canary is a test assertion, not
a hardware guard page or full overflow detection.
