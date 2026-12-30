# 0048 — Trusted runtime driver catalog

## Decision

Keep driver discovery, source selection, authentication, native activation and
device binding separate. A trusted catalog maps a device's ordered compatible
strings to a module locator, exact module identity, signing algorithm and key,
and its native backend, context and ABI binding plan. The selected entry owns
that composition, so the caller does not need to guess a path or supply a
different native binding plan after selecting a device.

```text
device description (DTB, static board, bus enumeration)
        |
        v
trusted catalog -- unique best exact compatible
        |
        +-- independent complete-image source (optional VFS adapter)
        +-- signature verifier + selected algorithm/key/module ID
        |
        v
existing native module runtime -- exact versioned service export
        |
        v
cnor.device.driver v1 -- cnor_driver_t -- probe / remove
        |
        +-- lease pins the module until successful device removal
```

A missing or ambiguous match is reported before reading a source. The
most-specific match wins regardless of catalog order. No less-specific or
unsigned fallback occurs when reading, authentication or activation fails.
The entry and source are provisioned by trusted composition code; an
untrusted image cannot nominate its own key, locator or ABI pointers.
The complete signed envelope is verified once. Only then is the inner
image parsed, its identity checked and its exact versioned driver export
required before staging. A driver must have a stop callback. The exported
descriptor must match the selected device compatibility exactly. Existing
`cnor_device_bind` calls the driver's probe and remove callbacks.

The catalog owns one loaded instance, not a global driver registry or an
arbitrary executable loader. Its stable instance contains an ordinary
module image, service lease and device binding. The same module identity
cannot be independently activated twice in one runtime. Another device
instance would require an explicit shared-provider policy, not implicit reuse.

Teardown removes the device first, retaining the lease if removal fails.
Only after successful removal does it release the driver lease and request
normal module shutdown. An external lease or dependent may defer shutdown.
Failed native code release can be retried without invoking stop twice.
Failed source close retains the tracked file in the independent VFS adapter,
and the caller must retry close before discarding the source or its mount.
A complete read and successful close precede any execution.

No allocations, threads, platform calls, filesystem or crypto library are
required by the portable catalog mechanism. It accepts caller-owned storage,
a verifier contract and a complete-image source contract.
The VFS adapter is a separate build target. Built-in drivers and the
headless kernel retain their original contracts and dependencies.

## Native fixture

The independently linked native image advertises the same result capability
as before plus an exact driver capability. The payload provides actual
probe/remove callbacks. Tiny architecture adapters obtain their addresses
relative to copied code; the native container remains free of global data,
GOT entries and unresolved relocation tables.

The signed smoke selects a synthetic device by its compatible string,
rejects a validly signed image under the wrong selected key or module identity,
then binds and removes the genuine driver. The existing external lease and
memory-protection checks remain. The source is no longer mounted when the
driver is removed. Native success requires the additional ordered marker
`signed driver catalog binding OK`.

## Boundaries

This is an explicit trusted runtime catalog, not automatic bus enumeration,
a background hotplug daemon, module dependency autoloading, or a parser for
untrusted on-disk catalogs. The trusted composition and portable ABI remain
responsible for device exclusivity, resources, serialization and stable
instance storage. Signature verification is authorization of native code,
not sandboxing; secure boot, key revocation and rollback prevention are
separate concerns. The native test exercises a synthetic driver, not a newly
implemented physical device driver.

## Verification

- 354/354 ordinary hosted C99 tests, without a cryptographic dependency.
- 358/358 tests with external FAT16/FAT32 images, hosted hardware W^X and
  the optional real Ed25519 adapter. Fourteen catalog cases cover selection,
  wrong key/identity/signature, absent stop or driver export, source and probe
  failure, descriptor mismatch, lifecycle, external leases, removal and
  release retry, and bounded VFS reads with retryable close.
- 36/36 catalog and module runtime tests with AddressSanitizer and
  UndefinedBehaviorSanitizer; strict core-only build, formatting and Doxygen pass.
- x86 Multiboot and ARM926 Versatile/PB (DTB): actual signed driver selection,
  callback execution and unload in Release and Debug; unsigned native module
  regressions also pass. No unresolved symbols in the six signed guest ELFs.
- DB2010/W810i QEMU model, pinned upstream revision
  `60db24c5ce984972a8d57a17ba61edafd08e09a2` with the existing W810i patches:
  Release and Debug load the signed driver from separate FAT32 Memory Stick.
  Release reads 6510 sectors in 6520 commands, Debug 7185 in 7195 commands.
  Both have zero writes and unchanged card images, two keypad IRQs,
  18 column reads and 38720/38720 exact observed LCD pixels.
  This is emulation, not a physical phone flash or hardware certification.
