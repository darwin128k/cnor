# 0028 — Static ELF32 loader and managed process lifetime

## Decision

An executable file is a bounded byte range; neither a filesystem nor a host
OS is necessary to create a process. Target identity is explicit, never
inferred from the build host. The optional components each retain their own
contract and compose with existing mechanisms.

```text
ELF32 bytes -> validated loadable segments -> private frame ownership
                                              |
                                     physical initialization backend
                                              |
                                   user mappings + separate stack
                                              |
                          managed instance -> existing task scheduler
                                              |
                                 exit / fault / backend failure
                                              |
                               unmap -> release -> return native lease
```

- `cnor_elf32`: bounded, alignment-independent little-endian file decoding.
  It accepts static ET_EXEC with PT_LOAD and PT_NULL only. Header/table bounds,
  target machine, file and memory sizes, power-of-two alignment, byte range
  overflow, sorted non-overlapping segments and file-backed executable entry
  are validated before loading. The subset follows the [ELF file header](https://gabi.xinuos.com/v42/elf/02-eheader.html)
  and [program header](https://gabi.xinuos.com/elf/08-pheader.html) specification,
  but deliberately rejects dynamic linking and writable-executable images.
- `cnor_process_pages`: one private ownership record per allocated frame.
  Record ownership before initialization or mapping. An injected whole-frame
  initializer zeros the page and copies only the bounded initial file bytes.
  No portable component assumes physical addresses are pointers. A failed
  initialization or map retains the frame for rollback. Unmap before release;
  if native cleanup fails, retain the record for a safe retry. Never free a
  mapped or foreign replacement frame.
- `cnor_process_load`: check the trusted user virtual range, page congruence,
  page-level segment overlap, capacity, existing mappings and separate stack
  with an unmapped guard page before materializing any page. BSS and unused
  portions of every page are zeroed. No source bytes are needed after success.
- `cnor_process_instance`: own the responsibility for loaded pages and select
  the existing cooperative or timer-preemptive process execution binding.
  Restore the previous root before reclaiming private mappings on exit,
  hardware fault or backend failure. A terminal instance cannot execute again.
  Retain its exit code or fault report. Return native page-table/continuation
  resources through an optional retryable callback after all owned pages
  are gone. The board's fixed native root pools are borrowed, not freeable
  physical allocations; the caller can reuse or reclaim its exclusive lease.

The existing physical and virtual mechanisms export their page granularity
through a tiny read-only accessor, so the owner checks the agreement without
accessing their internal fields. No kernel module is mandatory merely because
an ELF loader exists, and no new hosted dependency or Python tool is added.

## Bare-metal integration

The test C99 source and narrow native syscall/start stub are linked as an
independent ARM or x86 ELF executable with two PT_LOAD segments: read-only
text and writable initialized data plus BSS. CMake embeds its original ELF
bytes as test input, not a flattened or hand-constructed machine-code blob.
The two processes each load their own code, data, BSS and guarded stack.
Their program probes initialized data, more than one page of BSS, and private
local values across hardware preemption. They rendezvous via a scalar syscall
that does not yield. Each must actually be interrupted. One exits normally;
the other attempts to write read-only code and is terminated by the hardware
fault. The shared scheduler completes, both native leases return, all
private user mappings are absent, and the allocator reacquires every saved
physical frame in the same order.

The common probe runs on x86, ARM Versatile/PB and DB2010/W810i, without any
firmware dependency or a filesystem. Each target requires the additional
`ELF32 process lifecycle OK` marker. For DB2010 use the isolated emulator
profile in [Decision 0027](0027-db2010-mmu.md).

## Verification

Hosted tests cover static ELF header and table corruption, wrong target,
truncated segments, overflow, disallowed permissions, invalid entry and
alignment, overlap and unsupported headers. Loader tests cover actual file
bytes, partial pages, BSS/stack zeroing, guard conflict, page overlap, capacity,
allocator exhaustion, initialization/map failure, unmap rollback retry,
foreign mappings, normal and fault exit, idempotent terminal cleanup and
retryable native reclamation.

The final runs passed 149/149 hosted C99 tests, five Release and one Debug
boot on each of the three targets (18 boots), with no undefined symbols in
the bare-metal images. Three additional traced Release boots recorded 12
user-mode timer IRQs each across the existing and ELF rendezvous fixtures.
The loaded failing process generated an additional native write-protection
fault at its read-only text address 0x40000000 on all three.
Core-only build, Doxygen and clang-format passed.

## Limits

The current native processors lack NX support for these legacy mapping types.
Read-only executable pages are enforced, but writable data cannot yet be
marked non-executable by these backends. This is a static controlled integer
program loader rather than a complete security boundary for arbitrary
untrusted binaries. There is no dynamic linking, relocatable image loader,
argument/environment ABI, filesystem, general exception coverage, SMP or
asynchronous process cancellation yet. Cancellation of a registered waiting
task must be designed with the scheduler rather than freeing its live state.
