# 0010 — Virtual memory as a replaceable address-space contract

Physical memory answers which frames can be owned. Virtual memory answers
which address reaches a frame. Neither mechanism owns the other.

```text
 Physical allocator                 Virtual address space
 (owned frame addresses)            (map / unmap / lookup)
             |                                 |
             +-------- target composition ----+
                                               |
                                     selected table backend
                                               |
                                       x86 MMU / CR3 / TLB
```

The independent `cnor_memory_virtual` target exposes a page-size-aware
interface for mapping, unmapping and looking up an arbitrary byte address.
The portable implementation validates alignment and adds the byte offset to
the returned frame. It owns no hardware tables, does not allocate frames,
and never releases a frame when unmapping it. The caller retains the backend
and supplies synchronization. A present mapping cannot be replaced without
unmapping it first. Readable mappings can permit or forbid writes; execution,
cache attributes and privilege are intentionally outside this first contract.

## First backend

The x86 adapter implements two-level legacy non-PAE 4 KiB pages with a
caller-provided aligned directory and bounded table pool. It limits addresses
to 32 bits, maps supervisor pages only, uses the present/writable bits and
invalidates a changed translation on the active CPU. CR3 installation and
CR0 paging/write-protect changes are isolated in assembly. The pool is
identity-accessible; individual empty tables are not reclaimed yet.
Activation requires a compatible Pentium-or-later virtual CPU, paging
disabled, interrupts masked and identity mappings for every live control
structure, execution address and stack.

## Bare-metal integration

The QEMU target keeps its physical allocator alive, selects two RAM frames and
maps the live image (including stack, GDT, IDT and reserved page-table storage)
and both frames at identity addresses. It also maps one frame at
`0x40000000`. After activating hardware paging, it accesses a byte offset
through the alias and the identity mapping, writes through the alias, and
verifies the data through the identity address. It removes the alias and
rebinds it to the second frame, checking the changed hardware read after TLB
invalidation. The read-only mapping is verified through the table and by
reading; a deliberate forbidden write would require a fault handler and is
not tested. The alias is removed, paging is disabled and the allocated frames
are released. No page faults, arbitrary address-space switching, user process
isolation, NX, SMP or demand paging are implemented.

## Verification

43 hosted tests pass (eight new virtual contract cases), five consecutive
QEMU boots print `CNOR: virtual memory OK` and exit successfully, Doxygen
and clang-format pass, and the freestanding ELF has no undefined symbols.
The base build does not depend on either physical or virtual allocation.
