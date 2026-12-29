# 0015 — Logical deadlines and timed task sleep

A task waiting for time should use the existing event suspension path
instead of polling the timer.

```text
 hardware timer -> completed IRQ -> logical deadline queue
                                           |
                                    expired callback
                                           |
                                    private task event
                                           |
                                      scheduler wake
                                           |
                                resume the sleeping stack
```

The independent `cnor_deadline` component uses caller-owned slots.
It accepts a positive relative delay, computes a non-wrapping 64-bit
absolute due tick, and delivers one-shot callbacks by due time and then
slot index. It rejects duplicate registrations, exhausted storage and
overflow. Active callbacks can be cancelled by their callback/context
pair. Callbacks run only after their slot is cleared; mutation of the
same queue during callback dispatch is rejected.

The distinct `cnor_sleep` component composes that mechanism with event
waiting. A task owns one outstanding sleep descriptor with a private
sticky event. The expiration callback signals the scheduler and stores
the logical delivery tick. If expiration precedes the wait registration,
the sticky event prevents a lost notification. A sleep can be reused
only after its notification has been consumed and completion verified.
The queue, scheduler, and descriptor must remain live and serialized
until completion.

The target masks interrupt delivery when arming and finishing the timed
notification; the existing native wait operation serializes consumption
and suspension. No application busy loop is needed. When no task is ready,
the scheduler stays on its own stack and waits for IRQ delivery.

## QEMU experiment

Two C tasks arm sleeps of four and eight delivered PIT ticks. The post-EOI
hook advances logical time by one per actual timer notification. Each task
blocks on its own event and sees expiration at exactly the requested
logical delay. The shorter deadline completes first; the idle path
executes HLT while tasks await their deadlines. Both tasks finish and
their stack pages are released. The UART prints `CNOR: timed sleep OK`.

## Verification and limits

81 hosted tests pass (eight deadline and four sleep cases). Ten Release
boots and one Debug boot pass, as do Doxygen, clang-format, and the base
build without the optional timing and scheduling components. The
freestanding Release ELF has no undefined symbols.

Logical ticks measure delivered notifications, not a calibrated wall clock.
If delivery is masked, hardware may coalesce pending interrupts; no
elapsed real-time guarantee is implied. Sleep cancellation, timeout races
against arbitrary external events, and SMP synchronization are not
implemented. The first target discards its queue and tasks only after
detaching the IRQ hook.
