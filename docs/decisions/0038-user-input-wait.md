# 0038 — Blocking input readiness through granted user handles

## Decision

The input FIFO and the existing `cnor.input.source` v1 remain independent
of a scheduler and retain their nonblocking behavior. A provider may now
also advertise `cnor.input.notification` v1, a separate native capability
with a nonconsuming readiness query and an exclusive attach/detach callback
binding. A queued event **or a loss indication** makes the provider readable.
Neither the source nor notification contract knows about a task, scheduler
or board.

The optional `cnor_input_wait` adapter composes a notification provider
with the existing sticky event and scheduler. It checks readiness and
registers the currently running task in the same serialized transition
while normal IRQ delivery is masked. If an old token remains after its
event was already consumed, it is discarded before waiting; an early
event is returned as ready, not lost. The producer's callback wakes one
registered task without executing it synchronously. A spurious callback
with an empty queue is ignored.

```text
 user WAIT(handle), then INVOKE(handle, 0)
                   |
       trusted grant wait operation
                   |
         cnor_input_wait adapter
           /                  \
  readiness query        sticky scheduler event
           |                  ^
     input FIFO               |
           ^                  |
     keypad IRQ ---- optional notification
```

The version-one syscall ABI gains operation 0x103, WAIT. Its first argument
is a live process-local handle and its second argument must be zero. A grant
may explicitly expose a wait callback in addition to its ordinary invoke
callback. The descriptor table checks the same exact capability lease;
a wait may return a successful blocking disposition only after registering
the running task. A stale or foreign handle, an unauthorized wait, or
nonzero reserved argument is denied. INVOKE retains its original return-only
rule; an ordinary operation cannot request suspension.

The DB2010 keypad offers the readiness interface alongside its existing
source. Its IRQ handler scans, queues transitions and optionally notifies
when readable. It has no scheduler dependency and refuses driver removal
while a subscription is installed. The notification and source are linked
by identity; the optional wait adapter also verifies that the user's leased
source is the same one it was bound to.

The current readiness subscription is exclusive and permits one registered
waiter per source; this is not multi-client event distribution. The
provider and caller serialize access with IRQs masked. A wait is a readiness
hint, not a reservation of an event; the user invokes the nonblocking read
after waking and may wait again if nothing is available. The process owns the
subscription for its lifetime, and the subscription must be detached before
freeing its storage. The existing terminal detach hook closes the notification
before releasing the service handles and private pages. Cancellation first
removes the scheduler's waiting registration, so the subsequent close
cannot leave a stale producer reference.

## Native proof

The same separate user ELF from Decision 0037 uses WAIT before each read
instead of requesting voluntary yield. The fixture no longer registers a
yield syscall for that program. The board first starts a process, lets it
enter WAITING with two live handles, and cancels it. Cancellation must
release the subscription, all leases and all private frames. A replacement
process with a fresh address space and descriptor namespace attaches to
the same physical input provider.

It must reach the scheduler's WAITING result twice, once before each
physical contact change. Only the matching device notification makes it
runnable; timer interrupts continue without making an input waiter ready.
After the actual press and release, the user program changes the LCD
rectangle as before, verifies denied unauthorized, stale and invalid
arguments, exits and releases the subscription, handles and pages.
The external QMP observer checks the separate cancellation marker, both
blocked periods, completion, two device IRQs, eighteen column reads and all
38,720 actual panel pixels. There is no polling loop consuming CPU time in
the waiting application.

## Reproduce

Use the model and commands from [Decision 0037](0037-user-service-api.md):
`CNOR_DB2010_USE_LCD=ON`, `CNOR_DB2010_USE_KEYPAD=ON`,
`CNOR_DB2010_USE_USER_SERVICES=ON` and target
`cnor_db2010_user_service_smoke`. No emulator overlay or W810i repository
change is needed.

## Verification

Eight additional hosted cases cover early readiness, blocking and wake,
spurious callback filtering, stale notification, queue loss, cancellation
and replacement, subscription exclusivity and detach retry, and WAIT
permissions on descriptors. The nonblocking user device bridge links no
wait or scheduler implementation; the wait bridge is a separate optional
build part, and the generic FIFO has no scheduler dependency.

235/235 hosted tests pass. Release, repeated Release and Debug DB2010
user-service boots pass with a cancelled waiter, two distinct blocked
periods in the replacement, two hardware IRQs and unchanged exact panel
capture. The former combined LCD/keypad IRQ probe still passes with eight
IRQs, ten events, 54 column reads and all 38,720 pixels. Headless DB2010,
ARM Versatile/PB with DTB and x86 Multiboot boots pass. Formatting,
strict Doxygen, core-only builds and the native link checks pass.
