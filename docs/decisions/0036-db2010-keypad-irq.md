# 0036 — Independent hardware interrupt routes and keypad input

## Decision

The DB2010 adapter now delivers two independent sources through the
unchanged portable `cnor_irq` dispatcher. Only the board-specific
controller knows the hardware bank and line numbers. TIMER1 uses primary
line 28 and secondary line 25; the keypad uses primary line 30 and
tertiary line 0, described by a named IRQ resource alongside its MMIO
range. The adapter reads the selected primary line once, reads only the
matching child selector, dispatches the normalized source, then
acknowledges the child controller before the primary controller.

```text
                  ARM IRQ entry
                       |
           DB2010 primary controller
              /                     \
 primary 28 / secondary 25     primary 30 / tertiary 0
              |                     |
        cnor_irq TIMER         cnor_irq KEYPAD
              |                     |
          cnor_timer          acknowledge + scan
              |                     |
        timer scheduling       cnor_input FIFO
              hook                   |
                              cnor.input.source
```

The optional keypad driver registers its callback while CPU IRQs are
masked, enables the tertiary route and enables the device IRQ. The
first scan captures initial held contacts; subsequent scans take place
only in the device handler. Acknowledging the device before scanning
allows a later change to assert a new request. The input source merely
drains the queue, masking/restoring normal CPU IRQs around each access
to serialize it with the producer. This is a single-CPU supervisor
contract, not a lock-free multi-CPU queue.

The driver masks its route, disables the device and unbinds the
handler during teardown. The timer route remains active throughout
and after keypad teardown. Optional tertiary mask/ack registers are
declared only in the keypad state profile; absent keypad hardware is
not accessed. No timer dependency is introduced into the portable
input contract or keypad matrix decoder.

A keypad IRQ is not a timer tick. The controller's supervisor scheduling
hook is invoked only by TIMER1, and its user-return dispatch result
requests a process quantum check only for TIMER1. Generic interrupt
delivery/completion semantics remain the same. The native keypad
probe does not claim user-process input delivery or physical-phone
contact debounce; contacts that change faster than the device's
pending latch and scan can still coalesce.

## Reproduce

Use the same model revision as [Decision 0034](0034-db2010-lcd.md) and
the commands in [Decision 0035](0035-db2010-keypad.md). The existing
model's contact IRQ and tertiary interrupt controller are used directly.
No W810i repository change, firmware image or submodule update is needed.

The guest waits with CPU IRQs masked between events, entering ARM
wait-for-interrupt and rechecking the leased input source on wake.
The host injects eight distinct contact states with QMP:
up, up plus soft-right, soft-right, release, digit five, release,
confirm plus right, release. The guest requires eight handler deliveries,
ten exact ordered events, advancing clock ticks and exactly one
scheduling hook per timer tick. It then withdraws the service,
disables the keypad route and verifies another timer interrupt.

The independent stopped-model snapshot must also report eight contact
changes, eight selected keypad IRQs and exactly 54 column reads:
six per scan, for one initial scan and eight delivered IRQs.
This rules out a hidden fallback that continuously scans the matrix.
The combined LCD smoke still compares all 38,720 panel pixels.

## Verification

The portable IRQ test suite includes separate handlers with distinct
contexts and removal of one without disturbing the other.

215/215 hosted tests pass. Keypad-only Release, Debug and repeated Release
boots pass with the exact guest event and independent model counts.
Combined LCD/keypad Release and repeated Release boots preserve all
38,720 panel pixels and the IRQ counts. LCD-only and headless DB2010,
ARM Versatile/PB DTB and x86 Multiboot boots pass. Formatting, strict
Doxygen and core-only builds pass, with no unresolved symbols in the
three new DB2010 IRQ images.
