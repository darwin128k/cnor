# 0024 — Resumable user continuations and blocking IPC availability

## Decision

Keep the native register image outside the portable process session. A prepared
image borrows exclusive architecture-owned storage. The existing process enter
contract now distinguishes initial entry from restoring a saved user continuation.
A syscall may return, exit, yield or block. A suspended session retains its
borrowed image and dispatcher; every interval restores the preceding address-space
selection before scheduling another task. The scheduler composition is optional.

```text
scheduler step -> process task -> select private root -> native user frame
       ^                                                |
       |                                                v
       +--- restore previous root <- yield / block / exit / fault
                                           |
                                    syscall dispatcher
                                           |
                                 bounded mailbox + event
```

The optional IPC channel binds one FIFO to a scheduler event and a single
receiver. The wait operation checks availability without consuming a message.
With IRQs masked, it registers a wait if empty and consumes a stale notification
left by an earlier dequeue. A successful send enqueues before signaling;
the receiver cannot run synchronously inside the sender. A blocked syscall
returns the successful wait result only when scheduling resumes it; the
receiver then dequeues through a separate syscall.

## Native boundary

- x86 saves the eight general-register slots, instruction pointer, flags and
  ring-three stack frame; the backend restores the trusted frame with IRET.
  Data segment selectors are normalized to the flat user data selector.
- ARM saves r0–r12, return PC, SPSR and banked user SP/LR; the backend restores
  the saved status and user registers with an exception return.
- The supervisor continuation is still CPU-local and exists only while a user
  interval runs. Each suspended image owns its native registers independently.
- Callers must not mutate an image, native register storage or mappings while
  suspended. Context storage is exclusively owned by that image. No allocation,
  hardware register layout or scheduler dependency enters the base process API.

## Verification

The shared bare-metal fixture has process A send and block waiting for a reply.
B receives, sends the reply (waking A), and voluntarily yields. A resumes at
the instruction after its wait, receives the reply and exits. B then resumes
and exits. Both check saved private registers, stack words and condition flags.
The scheduler must report WAITING, READY and COMPLETE in the expected order;
the prior root must be restored after every interval. Existing four memory
isolation violations still terminate only the offending session.

Hosted cases cover suspend/resume, mismatched image, task disposition and
channel early notification, blocking, stale notification and receiver denial.
The mechanism is single-CPU, cooperative and restricted to the existing
controlled integer user fixtures. Hardware user-mode preemption, general
exception coverage, cancellation, process loader and SMP remain separate work.
