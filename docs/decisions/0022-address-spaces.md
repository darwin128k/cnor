# 0022 — Independent hardware address spaces

```text
                cnor_space selector (one CPU)
                          |
                   native select
                 /                \
              x86 CR3         ARM926 TTBR + TLB flush
                 |                |
             table root A <--> table root B
                 |                |
             same user VA       same user VA
                 |                |
             private frame A    private frame B
```

The independent memory-space selector borrows native contexts and records
the active one only after the backend succeeds. Selection of the same
context is a no-op; a failed change preserves the previous selection.
The two native backends switch page-table roots while translation remains
enabled. Entering and leaving flat addressing are explicit operations.

The virtual mapping contract adds user-readable pages separately from
supervisor-only mappings. A user mapping's writable flag applies to user
access. ARM926 AP=10 also allows supervisor writes; the contract does not
promise that a user-read-only page is immutable to the supervisor. x86
checks the user bit in the leaf PTE and permits its propagation at the
directory level. All shared kernel mappings remain supervisor-only.
Existing supervisor mappings retain their semantics.

A shared QEMU test allocates two distinct physical frames, builds two
independent native roots, maps the live kernel identity range in each,
and maps the same virtual address to different frames. It alternates
the roots, writes to each alias, verifies the private values, returns
to flat addressing and releases the frames. Both ARM and x86 report
independent spaces OK. Hosted tests cover selection failure, no-op,
deselection and user permissions.

This proves independent native translations, not yet process scheduling
or user-mode enforcement. User-mode entry, system calls and actual
permission faults are the next step. MMU support remains optional.
