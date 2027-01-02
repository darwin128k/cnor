# 0138: Pin module-owned deferred deadline callbacks

The existing independent deadline queue delivers a one-shot logical
notification after removing its exact registration. It supports cancellation
by handler and context and rejects mutation during dispatch. It does not
know what owns the callback.

The optional `cnor_module_deadline` runtime target composes this queue with
the same active-module service lease used by managed IRQ and periodic timer
bindings. The lease is acquired before registration. A stable resident
trampoline holds the lease across the entire module callback, then releases
it after the callback returns. The queue's slot has already been cleared.
Successful delivery leaves the binding reusable without a separate cancel.
Cancellation before delivery removes only that exact registration, then
releases the lease. A mismatched registration leaves the lease held.
A failed release, including one after callback delivery, retains the
detached binding for explicit cancel retry; no callback is delivered again.

Each binding has its own token. Two deadlines with the same module
callback and context can coexist and expire separately. A copied binding
cannot cancel its original; reentrant detach and queue mutations during
dispatch are rejected. A full or overflowing queue releases the provisional
lease, or retains it if release fails. There is no new reference counter,
loader policy, or queue implementation; neither core nor LH changes.

The caller supplies stable storage and keeps the queue and runtime alive.
The caller serializes runtime and queue operations, including interrupt
dispatch; when dispatch occurs in an interrupt, runtime access must also
be protected against that interrupt. The trampoline performs only the
existing reference unlink after module code returns, never automatic
module teardown. The callback must obey the queue's non-reentry rule.
The bridge does not install a hardware timer, execute arbitrary deferred
work outside the deadline queue, manage tasks or DMA, or provide SMP
synchronization. Untracked module work still requires explicit ownership
and quiescence. No changes to native image format or boot/service protocol.

## Verification

- Linux Release: 594/594; standalone runtime Debug: 61/61.
- Seven new deadline binding cases cover expiration, cancellation, full
  and overflowing queues, unavailable module, copied binding, reentrant
  operations, mismatch, release retries after both delivery and cancellation,
  and two independent callbacks with the same underlying context.
- A signed resolver staging fixture verifies that pending work prevents
  image release, the callback executes once, and the graph can then unload.
  This is a synthetic staged image and logical deadline fixture, not a
  physical timer or actual callback from staged machine code.
- ARM926 Versatile/PB and x86 QEMU native suite: 73/73 each. DB2010 enabled
  image build, three FAT32 test images disabled; no DB2010 hardware run.
- Doxygen, namespace and formatting checks pass. Meson mirrors CMake;
  local verification uses CMake.
