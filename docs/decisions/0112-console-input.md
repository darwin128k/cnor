# 0112: Read the console through UART interrupts

Until now CNOR could only print. This is the first step towards a system that
one can talk to: a program that waits for input needs a console that delivers it.

## Contracts

`cnor/console/reader.h` is the counterpart of `cnor/console/writer.h`: one
nonblocking call that returns the bytes available now. It answers `DATA`,
`EMPTY`, `LOST` or `INVALID`. Waiting stays with the scheduler and its events.

`cnor_console_input` is a bounded byte queue over caller-owned storage, between
a serial interrupt and the reader. A full queue keeps what it has, marks a loss
and refuses further bytes until the reader has seen it. The reader therefore
gets everything before the gap, then `LOST` once, then what came after. A
command line with a hole in it can be dropped instead of being executed.

`lh_spsc` of LH was considered. It allocates its state, and the kernel has no
heap, so it does not fit here.

## Interrupt controllers

Both controller adapters passed exactly one source, the timer. They now take
the serial port next to it:

- x86: IRQ4 has its own gate. The entry keeps the source in a saved register,
  so the layout of the interrupt frame did not change.
- PL190: `cnor_pl190_route` enables a device source. A pending timer goes first.

Only the timer runs the scheduling hook and consumes a quantum, in supervisor
and in user mode, as DB2010 already does with its keypad.

The handler empties the receiver completely. The 8259 is edge-triggered and
would not announce the rest. A parity, framing, break or overrun error is
recorded as a loss.

## Limits

- The bytes are raw. Echo, line editing and the carriage return that terminals
  send are the business of a later layer.
- User processes have no access to the console yet.
- DB2010 has no console input; its keypad is unchanged.

## Verification

Seven hosted tests cover order, wrapping, overflow and invalid use of the queue.

The x86 and ARM Versatile smoke tests start the serial port only after the
reading task sleeps, so an interrupt wakes it. `check-qemu.cmake` sends the line
through the standard input of QEMU. The guest gives up after a bounded number of
timer ticks when nothing arrives.

- Linux: 460 CTest tests pass; Windows: 426 Meson tests pass.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass.
- Input that comes in pieces with pauses, and a line much longer than the queue,
  were tried by hand on both boards. Without any input the probe fails, as it should.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
