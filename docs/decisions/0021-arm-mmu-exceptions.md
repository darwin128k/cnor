# 0021 — ARM926 virtual memory and synchronous exceptions

The virtual-memory mechanism does not know which CPU owns the page
tables. The same alias test and the same two fault scenarios now run
on x86 and ARM. Hardware layout and exception return stay in adapters.

```text
             shared QEMU translation and fault probes
                   |                       |
             cnor_memory_virtual      cnor_exception
                   |                       |
         map / unmap / lookup       normalized event -> action
                   |                       |
           native page tables        native fault frame
           /             \           /               \
     x86 non-PAE      ARM926     x86 #PF / #BP     ARM data abort
           \             /           \               /
             actual RAM alias           retry same instruction
```

## Native ARM boundary

The ARM926 adapter uses a caller-reserved 16 KiB first-level directory,
1 KiB coarse second-level tables, and 4 KiB small pages.
Domain zero is a client, so the MMU checks access permissions.
All four subpages have equal access: AP=01 permits supervisor writes,
and AP=00 with S=1/R=0 permits supervisor reads but not writes.
The other domains are inaccessible. Descriptors are unbuffered and
uncached; the initial adapter requires both caches disabled. It drains
writes and invalidates the TLB on active mapping changes.
Table storage is bounded and not reclaimed until the space is reset.

The native data-abort handler has its own banked stack, preserves
the supervisor register continuation, reads FAR and DFSR, and retries
the faulting instruction only if the independent policy returns RESUME.
Unrecognized faults, faults outside supervisor mode and missing policies
stop rather than pretending recovery. See the [ARM926EJ-S Technical
Reference Manual, DDI0198D, chapters 2 and 3](https://ww1.microchip.com/downloads/en/DeviceDoc/ARM_926EJS_TRM.pdf).

ARM926 does not report the read/write direction in DFSR. The exception
contract now allows ACCESS_UNKNOWN for a genuine data-access fault.
This appends a value, preserving all existing classifications. The
x86 adapter still distinguishes reads and writes. The common policy
expects the classification each native CPU actually supplies; it never
invents a direction or treats an unknown access as permission to write.

## Verification

The shared alias probe writes to an allocated frame through a different
virtual address, rebinds that alias to a second frame, reads through a
read-only mapping and then rebinds it writable. The shared fault probe
runs twice: once with an unmapped page in an existing second-level
table, and once with a completely absent first-level entry. For each
alias the policy installs a read-only mapping on the missing read and
rebinds it writable after the real protected write. The original
instructions retry and the final RAM contents and mapping cleanup are
checked. The independent x86 breakpoint probe is retained.

ARM QEMU interrupt tracing confirms four data aborts and their matching
exception returns in the Release image:

| Fault address | DFSR | Reason |
| --- | --- | --- |
| 0x40000040 | 0x7 | Page translation |
| 0x40000040 | 0xF | Page permission |
| 0x50000040 | 0x5 | Section translation |
| 0x50000040 | 0xF | Page permission |

The returned PCs identify the original LDR and STR instructions in
the disassembly. Both architectures pass five Release runs and one
Debug run, including the previous task, timer and wait/sleep probes.
All 93 hosted C99 tests, the core-only build, formatting and Doxygen
pass. The two freestanding images have no unresolved symbols.

## Limits

These are single-CPU supervisor-mode probes with IRQs masked during
the temporary active space. The board identity-maps the live image,
low vectors and stacks, then disables the MMU before continuing
its timer and scheduler probes. This is not yet a persistent per-task
address space, user-mode isolation, cached execution/coherency or
general fault recovery. Prefetch aborts and other native exceptions
remain unsupported. Memory protection is an optional contract, not
a mandatory requirement on platforms without a compatible MMU.
