# 0029 — Cancel suspended processes without leaving live notifications

## Decision

Termination is an explicit lifecycle transition, not freeing a stack while
a wait queue still holds its address. All these operations are serialized
between scheduler intervals or in the existing masked terminal boundary.

```text
ready / waiting / suspended continuation
          |
    cancel scheduler registration + terminal outcome CANCELLED
          |
    remove terminal slot (no callback / event pointer)
          |
    detach all private notification producers
       |              |
    close IPC      cancel deadline / discard sticky event
          |
    unmap private pages -> release -> return native lease
```

- The generic scheduler gains cancellation of ready/waiting registrations
  and removal of terminal registrations. Removing one slot preserves the
  next round-robin choice, clears its borrowed callback, context and event,
  and makes bounded storage reusable. Busy mutation is rejected. Cancelling
  one waiter neither consumes a shared event nor removes other waiters.
- The independent sleep composition can cancel its exact deadline callback
  or discard an already-delivered private token after the owner is detached.
  It refuses while a task still waits or the deadline queue is dispatching.
- The optional IPC channel can close for its owner only after no task waits
  on it. It drops queued scalars and the private event token, detaches its
  scheduler, and denies future send/receive/wait operations. The routing owner
  must remove other references before freeing the channel storage itself.
- A managed process is now registered through its own binding operation.
  Cancellation detaches its registered slot before recording the terminal
  outcome and clearing borrowed session references. The existing cooperative
  or timer-preemptive continuations cannot be resumed after cancellation.
  A separate optional terminal-detach callback runs **before** frame or native
  storage release; it owns removal of external notification/routing
  references. Failed detach/reap operations retain ownership for retry.
- Normal exit and fault still reclaim pages and native resources. Their
  terminal scheduler registration can be explicitly unregistered after the
  scheduler step; instance storage is reusable only after both reap and
  unregister succeed. A cancelled process removes its registration itself.

## Native test

On each board the independently compiled ELF program can choose a mailbox
wait, a logical deadline sleep, a voluntary yield, or normal exit from its
trusted role. The shared probe loads two private images and executes them
until the first blocks on the mailbox and the second blocks on a sleep.
It refuses to resume the cancelled first process, closes its channel,
rejects a later send, and reuses the first root and reclaimed pages for a
voluntarily suspended replacement. That continuation is cancelled too. A
third image on the returned root exits successfully while the second original
task is still waiting. Cancelling the remaining sleeper removes its alarm;
advancing past the deadline produces no stale notification. The scheduler
becomes idle and the physical allocator reacquires all original frames.
The program explicitly exits with failure if either cancelled wait or yield
ever returns to user mode. This verifies actual user continuations without
depending on a UI, filesystem or firmware.

## Verification and limits

Hosted tests cover ready, waiting and yielded cancellation, round-robin
cursor and slot reuse, busy rejection, a shared event with surviving
waiters, early-expired and active alarm cancellation, dispatch-time rejection,
mailbox close and late sends, and a failed notification-detach callback that
retains pages until a successful retry.

The final verification passed 161/161 hosted C99 tests, five Release and
one Debug QEMU boots on each of x86, ARM and DB2010 (18 boots in total),
with no undefined symbols. Core-only build, Doxygen and clang-format
checks also passed.

This is single-CPU cancellation between execution intervals. It does not
kill a task in the middle of a native syscall/IRQ callback, implement signals
or arbitrary concurrent cancellation, or free shared producers without
explicit ownership. The native test advances the deadline logically after
cancellation; the separate existing hardware-timer and timed-sleep probes
still verify real timer delivery on all boards.
