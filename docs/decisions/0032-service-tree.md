# 0032 — Common native service contract

## Decision

A physical-device description answers what hardware exists and how it is
connected. A service description answers what is available to consumers
after providers have initialized. These two trees need not be identical:
a controller can expose multiple services, and a software-only service
need not correspond to a physical device.

```text
   board description --> driver binding --> initialized provider
                                                 |
                                      publish service (ID)
                                                 |
                  service registry <-------------+
                        |
                  parent / dependencies
                        |
           capability name + exact version
                        |
                    acquire lease
                        |
                 typed native interface
                        |
                      consumer
```

The optional `cnor_service` mechanism has caller-owned storage, a nonzero
registry-local identity, an optional parent provider, explicit additional
dependencies, and zero or more versioned capabilities. It does not import
timer, display, input, device binding, scheduler or filesystem code. The
registry can contain multiple roots; children can be enumerated by ID.
A software service uses the same contract as one offered by a driver.
The owner is responsible for making the service operational before publishing
it and keeping its metadata and native interface objects alive.

I/O Kit's service and provider relationships are a useful architectural
reference, not an API to reproduce:
[Apple I/O Registry](https://developer.apple.com/library/archive/documentation/DeviceDrivers/Conceptual/IOKitFundamentals/TheRegistry/TheRegistry.html).

## Dependencies and lifetime

Publish requires an existing parent and all declared providers, so a newly
published descriptor cannot introduce a cycle. Duplicate IDs, duplicate
requirements, self-dependencies and duplicate capability keys are rejected.
A consumer acquires a capability by exact contract name and version and is
given a borrowed native interface through a stable caller-owned lease.
There is no implicit version negotiation, global registry, reference-count
wrap, allocation or dynamic type cast. Native callers know the exact
interface type promised by the capability's name and version.

Withdrawal is refused while another published service depends on the provider
or an active lease refers to it. Only after withdrawal may an owner stop its
driver and release the backing objects. Release checks the identity of the
actual linked lease record; copying a lease does not grant another reference.
Callers must serialize all registry use, including provider teardown.
This is a trusted in-kernel C contract, not a security boundary or user ABI.
A future module loader will still need a separately versioned binary
interface, relocation, symbol resolution, executable memory management and
explicit unload ownership. Drivers currently compile into selected images;
binding and service lifetimes operate at runtime.

## Native proof

The ARM Versatile/PB smoke target publishes a small board-provider tree
with a read-only `cnor.time.source` version 1 child supplied by the already
bound SP804 timer. The consumer enumerates the child, acquires its exact
capability, reads the delivered tick counter, waits for another hardware
interrupt, and reads the advanced counter through the same typed interface.
Withdrawal is refused while the child or live lease exists; the lease is
released, then both services withdrawn. The probe registry is temporary,
not a system-wide device manager. Clock readings are delivered logical ticks,
not guaranteed wall time. Neither display nor input is mandatory.

## Verification

193/193 hosted tests pass (8 new); cases include invalid descriptors,
parent and explicit dependencies, bounded capacity, exact version matching,
multiple simultaneous leases, rejection of copied leases, slot reuse and
independent registries. The formatter and strict Doxygen generation pass.
Core-only builds omit service discovery, and the standalone implementation
also compiles freestanding for x86. Regression boots on x86 and DB2010 pass.
The ARM smoke script requires `CNOR ARM: native time service OK`.

Five ARM Release boots and one Debug boot pass, with no unresolved symbols.
Eight regression and native-service boots in total.
