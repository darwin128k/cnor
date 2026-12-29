# 0045 — Exact versioned service bindings for runtime modules

## Decision

A built-in provider and a loaded provider use one contract. Do not
invent a second symbol resolver or dependency graph for file-loaded
modules. The optional module runtime already owns a service registry;
each active module now advertises its ordinary lifecycle identity and
zero or more typed, versioned capabilities in that registry.

```text
             built-in or file-loaded module
                         |
                  same binding plan
                         |
        import (provider ID, contract, version)
                         |
             exact service registry lookup
                         |
        provider lease -----> typed interface
                         |
             start / active / stop
                         |
                    release lease
```

A provider identity is a logical runtime-local role, not a physical
board or implementation type. A replacement can provide the same role
and exact interface version. Different versions may coexist; an import
never silently chooses a different version or provider.

The caller supplies stable typed export objects, a list of import
declarations, and an initially empty array of interface pointers in
declaration order. The registry resolves imports and retains intrusive
leases before any start callback runs. The module uses its existing
callback context to access those typed interface slots and initialize
its exported objects. Publication remains inaccessible through runtime
operations until start succeeds. Partial import resolution, duplicate
publication or failed start releases all acquired imports and clears
the corresponding slots. The ordinary start/stop API remains
available for modules with no bindings.

Stopping a provider fails while any consumer holds an import lease
or an external caller holds an acquired export. Stopping a consumer
first withdraws its own exports, then invokes its stop callback with
its imports still live, and finally clears its slots and releases
the acquired leases. Thus there is no interval in which the consumer
can legally call a dismantled provider. Modules with explicit ID-only
dependencies retain the existing dependency semantics as well.

The maximum default is eight imports and eight exports per module.
There is no heap, filesystem, global registry, or new mandatory kernel
subsystem. Operations remain serialized and trusted; code must not
retain interface pointers after the corresponding lease ends.
The existing boot session is unchanged; built-in modules using this
runtime are not started twice.

## Pointer-free native image version two

Version one remains supported by the unbound loader. Version two
extends its 36-byte header with two little-endian 32-bit counts at
offsets 36 and 40, for imports and exports. The ordinary list of
dependency IDs follows the 44-byte header; the capability records
follow that list. Imports come first and exports second.

Each capability record is exactly 40 bytes:

| Offset | Field |
| --- | --- |
| 0 | Nonzero provider ID; exports require the image's own ID |
| 4 | Nonzero exact interface version |
| 8 | Nonempty terminated contract name, zero-padded to 32 bytes |

Records on disk contain neither native pointers nor relocation
entries. The parser rejects malformed names and padding, duplicate
keys, self-imports, mismatched export identity, truncated records,
out-of-range counts and incorrect total length. The loader compares
the complete manifest against an explicitly supplied trusted binding
plan before staging. The plan defines the actual C types and writable
interface storage on the native side; no raw C struct is deserialized
from disk. The runtime verifies the exact active provider's capability
before executing the module start callback.

This is still privileged trusted native code, with explicit
composition and no implicit search of kernel symbols. It does not
introduce arbitrary native relocations, a general ELF module ABI,
automatic discovery, signatures, or a hardware-enforced W^X policy.
A successful manifest match is an ABI agreement, not authentication
or proof of what arbitrary executable code does.

## Verification

The separate C99 native fixture imports a callable interface from a
built-in provider, invokes it during start and again during stop, and
publishes a typed result object registered through the same service
registry. A consumer acquires the exact result version; that lease
prevents unloading the file-backed module. The imported service lease
alone prevents stopping the built-in provider (the test file has no
plain module-ID dependency). After source unmount and clearing the
original file buffer, both interfaces remain usable until their
respective release. The fixture derives the manifest names and ABI
version from one header shared by its C implementation and assembler
record declarations. The resulting binary has no runtime relocations
or unresolved symbols.

Six focused hosted tests cover manifest parsing and truncation,
binding-plan mismatch before staging, wrong active provider version,
invalid or duplicate declarations, partial acquisition and start
rollback, bidirectional static/dynamic import and exported service
leases. The original version-one regression cases remain in the suite.

All 330 hosted tests pass (328 ordinary plus two independently
generated FAT image tests). All 17 runtime/image cases pass under
ASan and UBSan with leak detection disabled in the restricted runner.
Native x86 and ARM Versatile/PB Release and Debug, including DTB,
FAT32 and protected user-file proofs, pass with the bound module.
The DB2010/W810i full card, LCD, keypad and protected user service
composition passes Release and Debug: 6,430/6,440 and 7,105/7,115
card sectors/commands respectively, zero writes and unchanged images.
Each run still verifies two keypad IRQs, eighteen column reads and
all 38,720 exact panel pixels. These are emulator results, not a
physical handset flash or deployment.
