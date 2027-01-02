# 0139: Pin module-owned scheduler tasks until retirement

The scheduler already owns exact callback/context registrations and their
ready, running, waiting and terminal transitions. A task may yield or block
while its native continuation still contains return addresses and borrowed
module data. Returning from a scheduler interval is not a lifetime boundary.

The optional `cnor_module_task` runtime target takes an ordinary active-module
service lease before adding the original execution callback and context to
the existing scheduler. It neither wraps the callback nor reimplements
task scheduling or stack switching. The lease remains held across yields,
waiting, wakeups, completion and failures. Copied bindings cannot detach
the original; a busy scheduler rejects removal and cancellation. Duplicate
or full registration rolls back the provisional lease, retaining it if
release fails.

Retirement is deliberately two-phase. Detach removes only an exact terminal
registration. Cancel first tries terminal removal, otherwise cancels a
ready or waiting registration between intervals and removes it. A mismatch
leaves the lease held without touching another task. The slot is reusable
once detached, but the module remains pinned until explicit release.
This lets resident management permanently retire a suspended native
continuation, cancel its outstanding notifications, and clean up its state
before allowing image unload. Release refuses an attached task and can
retry without registering the removed task again.

The caller supplies stable storage and serializes runtime and scheduler
operations, including interrupts, keeps preparation alive before add,
and keeps the registration's state and callback alive until detachment.
A raw scheduler operation on a managed pair is forbidden. Only after
detachment and retirement may the caller release the lease. The bridge
does not destroy native contexts or stacks, execute cancellation handlers,
manage external event producers or deadlines, or provide SMP
synchronization. Those resources must be retired or separately pinned.
No new scheduler, generic ownership model, or dependency in core;
LH and native image/boot/service formats are unchanged.

## Verification

- Linux Release: 602/602; standalone runtime Debug: 69/69.
- Seven new task cases cover yield/wait/wake/finish, cancellation of ready
  and waiting work, failure, duplicate/full registration, copied binding,
  reentrant detach/cancel/release, mismatch, and release retry after
  detachment. A late event does not resurrect cancelled work; the module
  stays pinned during cleanup after the slot is reusable.
- A signed resolver staging fixture proves no code release while the task
  is live or while its detached lease is retained, and normal unload after
  retirement. The fixture uses a synthetic resume operation, not a
  context switch into staged machine code.
- Native QEMU x86 and ARM Versatile/PB suites: 74/74 each. DB2010 enabled
  image build, three FAT32 test images disabled; no DB2010 hardware run.
- Doxygen, namespace and formatting checks pass. Meson mirrors CMake;
  local verification uses CMake.
