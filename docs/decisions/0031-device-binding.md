# 0031 — Resource descriptions and explicit driver binding

## Decision

An optional device description carries a platform-assigned instance ID,
an ordered list of compatible strings, and named resources. Initial resource
kinds are MMIO byte ranges, port-I/O byte ranges, controller-relative IRQ
lines, and fixed clock frequencies. Names are unique per kind within a
device. An IRQ line is not a globally assigned interrupt number.
The descriptor holds already-translated resources, not pointers into MMIO.

```text
 static board data     DTB adapter      ACPI / bus enumeration
        |                    |                     |
        +--------------------+---------------------+
                             |
                     cnor_device_t
                   compatible + resources
                             |
                     cnor_device_bind
                             |
                       selected driver
                  probe / remove lifecycle
                             |
               existing mechanism or service
                timer / display / input / ...
```

Only static board data is implemented in this decision. DTS is a source
format for a future DTB adapter; parsing and bus address translation need
separate validation. The adapter will provide trusted, normalized
descriptions with bounded storage and terminated strings. The kernel
does not depend on DTS, ACPI or any driver registry.

Linux Device Tree binding and Apple I/O Kit matching are useful
architectural references. See
[Linux and the Devicetree](https://docs.kernel.org/devicetree/usage-model.html)
and [Apple device matching](https://developer.apple.com/library/archive/documentation/DeviceDrivers/Conceptual/IOKitFundamentals/Matching/Matching.html).
CNOR does not implement their APIs, object hierarchies or automatic loading.

## Selection and lifetime

The caller supplies a finite array of driver descriptors. Exact compatibility
strings match in description order, independent of driver-table order.
The most specific unique match wins. Duplicate best matches refuse activation.
Unknown devices are normal, and a failed probe does not silently fall back to
a different driver. All candidate descriptors and the device resources are
validated before calling a driver.

A binding owns neither the description nor the driver context. The caller
keeps those objects alive and provides one serialized binding per physical
device. Independent instances have independent state. A probe must roll back
failure before returning. Remove must quiesce hardware and release references;
a failed remove retains the binding until a successful retry. Recursive
operations on the same binding are rejected. There is no global registry,
resource reservation, automatic IRQ routing, automatic bus enumeration,
hotplug, service publication or untrusted-user access in this milestone.

## First native consumer

The Versatile/PB board describes its SP804 timer with an `arm,sp804`
compatibility string, register range, PL190 controller ID and line,
and input clock. The timer composition selects its driver using the portable
binding mechanism, validates native address, extent, frequency and interrupt
limits, then sets up the existing SP804/PL190 adapters. A real hardware timer
interrupt and logical deadline prove that the matched driver works. At the end,
module teardown releases the binding before reporting success.
The native controller base is still board data; generalized bus and IRQ-domain
registration follow later. x86 and DB2010 keep their existing bindings.

## Verification

185/185 local hosted tests pass (12 new), including malformed resources,
preference and ambiguity, missing drivers, activation failure without fallback,
retryable teardown, two independent instances and recursive operations.
Formatting and strict Doxygen generation pass. Core-only builds exclude
the device components; the standalone binding libraries compile freestanding
for x86 and ARM. Release regression boots pass on x86 and DB2010.
Six ARM Release boots and one Debug boot pass, with
`CNOR ARM: described timer binding OK` required by the smoke script.
The ARM executable has no unresolved symbols. This tests matching and real
timer activation, not yet native display and keypad drivers.
