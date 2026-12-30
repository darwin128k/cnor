# 0049 — Transactional runtime dependency resolution

## Decision

Keep module order and ownership independent of native code, storage and
device discovery. A trusted graph specification declares a module ID,
plain dependency IDs and its exact-version native binding plan.
Each new activation is either a trusted built-in descriptor or a signed
native image with a trusted source locator, algorithm, key and backend.
The catalog selects the driver root by its existing compatible rule;
the root specification must match that rule's identity, signer, locator
and native context exactly.

```text
device catalog -> selected driver root
                          |
              trusted reachable dependency graph
              plain requires + versioned imports
                          |
              validate identities, imports, capacity, cycles
                          |
              topological order (bounded caller-owned slots)
                          |
      existing provider -> lease     missing -> activate
                          |
              signed images: authenticate, match manifest, stage
                          |
              ordinary runtime -> driver lease -> probe
                          |
              remove -> release -> reverse-order unload
```

The resolver discovers reachable nodes iteratively. It treats an already
active prerequisite as a terminal borrowed node and pins it through an
ordinary runtime lease. A versioned import must exist at the exact
version in the borrowed provider or in the trusted plan of a new provider.
The same dependency reached by multiple edges is visited only once.
Duplicate catalog IDs, invalid declarations, missing dependencies,
incompatible interfaces, insufficient graph or runtime capacity and
dependency cycles are rejected before invoking activation callbacks.
The ordering does not recurse on the C stack or allocate memory.

A root already active is not silently adopted; it may belong to another
transaction. For missing modules, the caller provides exclusive stable
activation state. Built-in descriptors are checked against the trusted
graph. Signed images are authenticated before any executable staging for
that node; the signer, module ID, complete ordered plain dependencies,
stop callback and exact binding plan must match. A valid signature alone
does not authorize an image that differs from the selected graph.
Each image is read once per attempted activation; there is no unsigned
fallback or alternative provider search. The graph is preflighted from
trusted metadata, not by executing or trusting arbitrary file contents.
An image failure during activation can still require rollback of nodes
that were successfully started earlier.

The transaction owns only nodes that it activates. Rollback and ordinary
unload proceed in reverse topological order. Removals stop at a live
external lease or failed native release, preserving remaining state
for retry. Borrowed prerequisite leases are released only after the
owned activations drain. Existing providers are never stopped by this
transaction. Callers must serialize all operations; callbacks cannot
reenter the resolver or runtime. Candidate graph specifications are
borrowed only during load, while referenced native binding plans,
descriptors and contexts remain stable through unload.

The module source interface belongs to the generic module mechanism.
Device catalog source typedefs retain their original API names.
The resolver is optional and has no filesystem or concrete cryptographic
dependency. The core-only build remains independent of all these parts.

## Native proof

The signed device fixture now imports its prerequisite through the
resolver instead of starting it manually. It first supplies a trusted
graph with an extra plain dependency that the genuinely signed driver
image does not declare. The provider activation is rolled back, with no
remaining modules, leases or driver starts. The correct graph then
starts the missing built-in provider, loads the separately signed native
driver, and invokes its native probe. An external capability lease delays
module unload after removal; retry releases the driver and then its
provider. The driver's stop callback still sees the live import.
The native smoke requires the marker `runtime dependency resolution OK`.

## Boundaries

Existing active providers are trusted by the runtime and checked by
identity and exact interface version, not reauthenticated by this resolver.
New signed native nodes must satisfy their individual trust policies.
The resolver uses bounded caller-owned storage and a deterministic scan
of the graph; it is intended for bounded module catalogs, not unbounded
package management. It does not discover buses or scan an untrusted
filesystem for arbitrary providers. Concurrent activation, sharing native
code arenas between distinct modules, optional dependencies, version
ranges, secure boot and key revocation remain distinct concerns.

Native smoke uses one genuine signed driver and one automatically
activated trusted built-in provider. Hosted tests also exercise a
chain of two independently sourced signed-image containers with a fake
verifier and staged callbacks to isolate graph behavior. This is not a
claim that two separate native executable arenas have already been
provisioned on legacy hardware.

## Verification

- 376/376 ordinary C99 tests without external cryptographic implementation.
- 380/380 with independently formatted FAT16/FAT32 media, hosted W^X and
  the real Ed25519 verifier. Twenty-two new resolver cases cover ordering
  and shared prerequisites, missing nodes, cycles, duplicate IDs, graph
  and runtime capacity, exact imports, preexisting provider ownership,
  failure and lease/release retry, reuse and signed image mismatch.
  Built-in-only graphs pass without source, scratch buffer or verifier.
- 58/58 catalog, resolver and runtime tests with AddressSanitizer and
  UndefinedBehaviorSanitizer. Core-only build, formatting and Doxygen pass.
- x86 Multiboot and ARM926 Versatile/PB with DTB: Release and Debug signed
  graph smoke and unsigned native module regression pass. All six signed
  bare-metal ELFs have no unresolved symbols.
- DB2010/W810i QEMU model, pinned upstream revision
  `60db24c5ce984972a8d57a17ba61edafd08e09a2` and existing W810i patches:
  Release and Debug resolve the signed driver from separate FAT32 Memory
  Stick. Release reads 6535 sectors in 6545 commands; Debug reads 7210
  sectors in 7220 commands. Both have zero writes and unchanged card
  images, two keypad IRQs, 18 column reads and all 38720 LCD pixels exact.
  No physical phone was flashed.
