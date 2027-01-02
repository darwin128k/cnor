# 0140: Verify native module resource lifetime and reload

The managed IRQ, periodic timer, deadline and task mechanisms already
compose a shared runtime service lease with independent core contracts.
Their focused tests used synthetic execution callbacks. The original
native module smoke did not link all four managed mechanisms into the
kernel or exercise callbacks from the staged native image together.

Extend the existing independently compiled, position-independent module
fixture. Its start callback installs four native callback addresses in
caller-owned test state; the local assembly resolves those addresses
relative to the copied payload on x86 and ARM without relocations or
kernel imports. Stop clears them. No exported module contract, native
container format or production ABI changes. The test verifies every address
is inside its own currently protected executable page.

The optional native dynamic-module smoke now registers the four resources
in one runtime. An ordinary image or catalog unload must reject the attempt
with four live root leases, then three, two and one. IRQ dispatch, timer
notification, deadline delivery and task resume execute independently
linked native callback code, and the test checks their side effects.
Exact IRQ and timer detach prevent further delivery. A task remains
pinned after detachment until explicit retirement release.

The same arena and stable registration storage are reused for a second
load, this time cancelling a pending deadline and a yielded task rather
than allowing both to finish. Both cycles require no late callbacks,
the expected module lifecycle and provider cleanup, no remaining
references or reservations, cleared executable storage and cleared native
callback addresses. Signed profiles continue to check authenticated
dependencies and independent provider lifetime. The new required smoke
marker is `module resource lifecycle and reload OK`.

The integration exposed a freestanding linkage defect: ARM GCC lowered
aggregate zero assignments in the four binding implementations to a
libc `memset` call. The native test-machine runtime had hidden that
dependency. The runtime now clears only its own fields explicitly after
LH has released its reference token, preserving the reusable detached
token state rather than overwriting it. The enlarged platform fixture
uses LH's existing memory fill for initialization. No hosted libc,
new library, runtime ownership model or dependency from core is added.

## Verification

- Four real QEMU FAT32/VFS boots: x86 and ARM Versatile/PB, each unsigned
  and signed. Each has two full load/retire/unload cycles with native
  module callbacks and the new required marker.
- The controller acknowledgment, timer programming, logical deadline
  advance and scheduler operations in this specific fixture are synthetic
  resident backends. Code execution and page protection are real native
  guest operations; this does not assert a physical IRQ or actual
  suspended native stack enters the loaded module.
- Linux Release: 602/602; standalone runtime Debug: 69/69.
  QEMU native test suites: 74/74 on both x86 and ARM.
- DB2010 enabled images build with Memory Stick and dynamic module
  options; no modified DB2010 emulator boot or physical flash operations.
- Doxygen, namespace markers and formatting pass. No changes to LH,
  filesystem providers, W810i repository or production module contracts.
