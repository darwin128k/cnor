# 0009 — Independent physical memory map and page allocation

The firmware map reports what physical RAM exists, not what the kernel may
safely overwrite. CNOR keeps the map and the allocation policy separate.

```text
Firmware memory map
        |
External loader adapter ---- consumed loader spans
        |                           |
Independent map contract            |
        |                           |
        +------ platform policy ----+---- live kernel image / stack / metadata
                        |
              physical page allocator
                        |
                 physical address
                        |
          target mapping / hardware access
```

The existing range and classification types now live under
`include/cnor/memory/`. The standalone `cnor_memory_map` component validates
sorted, non-overlapping ranges, classifications and overflow. Boot validation
delegates to it; it has no dependency on boot protocols.

The optional `cnor_memory_physical` component manages one bounded,
page-aligned arena. The caller chooses its base, size and power-of-two page
size and supplies page slots. Only complete pages contained in available RAM
are candidates; gaps, device ranges and partial pages are unavailable.
Any reservation touching a page excludes the whole page, even where
reservations overlap. Adjacent available descriptors are conservatively not
merged. The allocator validates inputs before writing slot storage.

Allocation returns the first free page's physical address, never a pointer.
Release requires a page previously allocated from this arena: misaligned,
out-of-range, reserved and already-free pages are rejected. An address above
4 GiB is supported by the portable contract, without requiring the host
pointer width to represent it. The caller serializes access, accounts for all
live memory and retains the slot storage; the map and reservations are needed
only for initialization. Ownership across callers is a higher-level contract.

## QEMU composition

The first target restricts its arena to 1–64 MiB with 4 KiB pages.
The Multiboot adapter copies the firmware map and reports the header bytes
and raw map it consumed. Loader modules are not supported. No unused loader
pointers are retained. The target excludes the entire linked image, including
the boot stack, BSS and page slots, and the consumed loader metadata.
Conventional low memory lies outside the arena. Only afterward does the
flat, paging-disabled i386 target dereference two allocated addresses, write
distinct words, read them back, release the pages and verify reuse.
It independently checks the selected addresses against the reserved spans
before the writes.

The QEMU smoke test requires all three markers:

```text
CNOR: kernel entry OK
CNOR: timer IRQ OK
CNOR: physical memory OK
```

## Verification

- 35 hosted tests pass, including ten focused physical-memory cases.
- Five consecutive QEMU boots pass with the RAM marker and success exit.
- Strict C99, Doxygen and clang-format checks pass; the ELF has no undefined
  symbols. The base kernel builds without the physical allocator.
- This is a deliberately bounded, first-fit allocator with caller-owned
  metadata, not a production allocator for arbitrary machines. No paging,
  virtual memory, dynamic reservations, SMP synchronization or protected
  user address spaces exist yet. Actual hardware remains untested.
