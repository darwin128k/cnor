# 0030 — Independent display and key input contracts

## Decision

Devices are optional, not part of kernel startup. Define the two contracts
without an MMU, interrupt controller, scheduler, filesystem, UI, bus model or
hardware-description parser. The root build composes them only when requested.

```text
             future device description / discovery
       (static board data, DTB, ACPI, enumeration, ...)
                           |
                    board / bus binding
                           |
                  device-specific backend
                           |
            +--------------+--------------+
            |                             |
     cnor_display_present           cnor_input_push
            ^                             |
            |                       cnor_input_poll
        pixel producer                    |
            +-------------+---------------+
                  future UI or service
```

DTS is source text for a Device Tree Binary (DTB), not executable driver code.
A future adapter may translate DTB properties into resource descriptions,
then match a compatible driver. Board bindings may also be constructed
statically. The display and input contracts do not depend on either route.
The Linux Device Tree documentation is a useful architectural reference:
https://docs.kernel.org/devicetree/usage-model.html .

## Display

A fixed mode exposes dimensions and a pixel encoding; the provider supplies a
synchronous rectangle transfer. A source may be a small tile instead of a
full-screen framebuffer. Bounds, encoding, row width, stride and readable
extent are validated before the callback. Arithmetic does not wrap at the
right/bottom edge or when computing the last readable row. A failed transfer
may have partially updated the device. Source storage is borrowed for the
duration of the call only, including failure.

Shared pixel encodings and size calculations now live in `cnor_pixel`, not
the boot namespace. The original boot format include remains compatible.
Neither the display contract nor the pixel helper draws anything.
No dynamic modes, mapping of physical framebuffer memory, GPU acceleration,
color conversion, asynchronous DMA or compositor is implied.

## Input

The initial key vocabulary covers navigation, numeric keypad and phone
controls. Drivers translate scan codes into normalized press, release and
optional repeat events. No text layout, key-repeat policy, device discovery
or IRQ implementation is implied. Other keys can be added as needed.

The queue uses caller-owned storage, independent of the scheduler. Producer
and consumer serialize access. A full queue discards the ambiguous batch
and reports a sticky loss before accepting another transition: the consumer
must discard its held-key state rather than treating a missing release as
a permanently pressed key. No hardware-state resynchronization is implied.

## Verification

Hosted tests use a mock pixel transport and two independent caller-owned
key queues. A separate board-specific driver and emulator test must prove
real LCD writes and keypad events. Existing boot validation uses the shared
pixel size calculation. The kernel composes neither display nor input by
default. No W810i emulator or firmware changes in this decision.

Local Release verification: 173/173 hosted tests (12 new), formatting and
strict Doxygen pass. The independent libraries compile freestanding for
x86 and ARM926. A core-only build does not produce either device library.
The unchanged x86, Versatile/PB and DB2010 smoke images all boot successfully.
These are regression boots, not tests of a physical LCD or keyboard.
