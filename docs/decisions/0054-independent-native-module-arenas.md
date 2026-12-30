# 0054 — Independent native module arenas

## Decision

A dynamically loaded provider must not need to be compiled into the kernel
in order to serve another dynamically loaded image. Introduce a small
optional reservation mechanism, not a second module resolver or a mandatory
kernel allocator.

```text
signed provider.cnm (id 1)         signed runtime.cnm (id 2)
        |                                     |
        | export cnor.test.input v1           | import exact id/name/version
        +------------- service lease <--------+
        |                                     |
 independent sealed page A          independent sealed page B
        |                                     |
        +------- cnor_module_arena_pool -------+
                         |
                  cnor_module_arena
                         |
                native protection backend
```

The optional `cnor_module_arena_pool` target depends on the existing arena,
not the resolver, device registry, filesystem, kernel, or platform. The
caller supplies disjoint, independently protected code regions and stable
slot metadata. Region addresses and extents are checked without overflowing
and overlapping ranges are rejected before native calls. The caller must
guarantee real accessible backing, exclusive metadata, no writable physical
aliases and region-specific protection. The pool does not discover RAM,
manage page tables, relocate code or allocate a heap.

A stable exact-identity lease reserves the first available region with
sufficient capacity and protection. Copying a lease does not grant ownership.
Initialization establishes the writable state and wipes that region. Staging
uses the existing arena's copy, sync, seal mechanism. A sealed-region address
is available only while its exact lease remains live. The caller must quiesce
execution and callable references before release. If a native unseal fails,
the region and lease stay occupied for retry; no other image can use that
region. A successfully released region can be reused. Native callbacks must
not reenter the pool; callers serialize it.

The x86 and ARM smoke compositions reserve two separate 4 KiB aligned pages
in the linked kernel's exclusive identity space, with one permission
backend per page. Each image takes a reservation only when staged, never
when its descriptor is prepared. Both receive actual controlled rejected
supervisor-store checks before publication, and both read-only translations
are checked while simultaneously active. Legacy x86 non-PAE and ARM926
still enforce supervisor read-only executable pages, not hardware W^X;
a requirement for W^X is explicitly rejected as before. The separate Linux
host W^X test remains unchanged.

## Independent executable proof

The signed provider has a separate C99 build target, independent ELF link,
pointer-free bound manifest (module 1, no imports, one export) and signed
envelope. Its service contract is separate from the driver fixture and it
only needs core headers. The driver (module 2) retains its exact import
and driver/result exports. No provider or driver implementation is linked
into the kernel; local function pointers are resolved position-independently
from each copied image. Both independently authenticated messages use one
ephemeral test key, deleted after signing; only the public key enters the
kernel. RAM extent mounts hold separate immutable files, and DB2010 reads
both files from the external FAT32 Memory Stick image.

The smoke first rejects a mutated provider signature, alongside existing
unsigned, tampered driver, wrong signer and wrong identity checks. An
authentic root with a mismatching trusted dependency plan activates and
rolls back the separately signed provider without starting the driver.
The corrected plan loads both images through the ordinary resolver and
catalog. Native service and driver callbacks are verified to reside in
different currently sealed pages. After the source mount is released and
its scratch overwritten, the imported provider remains callable.

The driver and provider each receive an independent external service lease.
Detaching while the driver lease is held removes the device but keeps both
modules alive. Releasing the driver lease permits its native stop to invoke
the still-live service, then its page is wiped and released. The provider
remains sealed and callable until its own external lease is released;
retrying detach finally stops it and wipes its page. Both slots must be
drained and every byte cleared before the protection space is disabled.
Failure with a live reservation is fatal to the smoke, not an excuse to
disable protection. The unsigned one-image profile still uses the trusted
built-in provider and the same pool mechanism.

New required native marker: `simultaneous signed modules OK`. It is emitted
only after successful complete proof, and verified in x86, ARM and DB2010
smoke scripts. This demonstrates two real simultaneous executable images,
not two mocked containers. It does not claim general ELF relocation,
arbitrary native plugin safety, unlimited pool capacity, production signing
key management, hardware W^X on legacy processors or physical phone flashing.

## Verification

- Seven focused hosted pool tests: invalid/overlap, independent regions and
  reuse, minimum policy and capacity, lease identity, failed initialization,
  failed seal, and retained reservation/retry after failed release.
- 417/417 aggregate tests passed with independently generated FAT16/FAT32
  images, Linux hardware W^X and RFC 8032 Ed25519 tests. 413 ordinary tests
  passed under AddressSanitizer and UndefinedBehaviorSanitizer (leak
  detection disabled). Standalone runtime 35/35 passed.
- Building only the pool target from the runtime project compiles the pool,
  arena and foundation math/bytes/view only. The minimal root kernel build
  does not pull in the pool or the runtime project.
- Signed and unsigned Release x86 and ARM native smoke passed; signed Debug
  on both also passed. All six kernel ELFs have no unresolved symbols.
- Doxygen and clang-format 19.1.7 passed.
- W810i DB2010 emulator signed Release and Debug card/LCD/keypad/user-service
  smoke passed: 6646/7381 sectors read, 6656/7391 commands, zero writes and
  unchanged card, two keypad interrupts and all 38720 LCD pixels exact.
  Both kernel ELFs have no unresolved symbols. No physical phone was flashed.
- Independent OpenSSL verification passed for all twelve signed envelopes
  (two per signed Release/Debug build on each of three platforms). Each
  independent ELF has no unresolved symbols, the native implementation
  symbols are absent from kernel ELFs, and no ephemeral private key remains.
