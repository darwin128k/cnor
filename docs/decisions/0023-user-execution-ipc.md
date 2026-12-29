# 0023 — Isolated user execution, scalar system calls and IPC

```text
         user image A                 user image B
         same code VA                 same code VA
         private data/stack A         private data/stack B
                   \                   /
                cnor_process + cnor_memory_space
                           |
              x86 CPL3 INT 0x80 / ARM USR SVC
                           |
                   cnor_syscall dispatcher
                  /        |         \
                exit      send     receive
                           |         |
                      bounded IPC mailboxes
                    (trusted sender / receiver)
```

The optional process mechanism validates an existing read-only user
entry and writable user stack, selects the prepared page-table root,
binds a trusted kernel caller context, enters the architecture-specific
continuation, and restores the former selection after an explicit exit
or user memory fault. The kernel never interprets a user-supplied pointer
as a trusted process or mailbox identifier. The caller owns all image,
dispatcher and session storage.

The syscall mechanism validates a unique, borrowed handler table.
It passes a 32-bit number and two scalar arguments, returns a status and
32-bit value, and distinguishes return-to-user from terminal exit.
Unsupported operations return an explicit status. Nested dispatch is
denied. On x86 the initial ABI uses EAX/EBX/ECX, with status in EAX and
value in EBX. ARM uses r0/r1/r2, with status in r0 and value in r1.
Only the adapter sees saved native registers. No syscall numbers are
hardwired into the portable dispatcher.

The independent IPC mechanism is a bounded, nonblocking FIFO mailbox
with caller-supplied storage. The sender is attributed by trusted
kernel context, and only the owner may dequeue. Full, empty and
unauthorized requests leave queued messages intact. The optional
mailbox has no dependency on the CPU, allocator or system call table.

## Native entry and isolation

x86 installs user code/data segments, a TSS with a supervisor stack
and an inaccessible I/O permission bitmap, and a DPL-three interrupt
gate. IRET enters CPL3; the interrupt gate restores kernel data
selectors and dispatches on the trusted stack. User-access page faults
are diverted to the running process, not the supervisor fault-retry policy.
See the [Intel SDM, volume 3A, chapters on protection and interrupts](https://www.intel.com/content/dam/www/public/us/en/documents/manuals/64-ia-32-architectures-software-developer-system-programming-manual-325384.pdf).

ARM sets the banked user stack, clears exposed general registers and
enters USR mode through exception return. SVC enters the supervisor stack.
Data and instruction permission/translation aborts originating in USR
terminate only the current user continuation via the banked abort stack.
See the [ARM926EJ-S Technical Reference Manual, chapters 2 and 3](https://ww1.microchip.com/downloads/en/DeviceDoc/ARM_926EJS_TRM.pdf).
Supervisor data-abort recovery remains separate.

Both boards use the same test composition and portable process, syscall
and mailbox code, but have their own native entry assembly and small
position-independent user fixtures. A shared physical code page is
user-read-only; each process receives a distinct zeroed writable data
and stack frame at the same virtual address. The fixtures exercise real
user stack reads and writes. The first user image sends a value, the
second receives it and sends a distinct reply, and the first receives
the reply on its next entry. An unknown syscall and an attempt to read
another process's mailbox are denied. Both private result words are
verified in physical memory after leaving user mode.

## Actual hardware verification

The shared probe intentionally attempts four forbidden user accesses:
read from the kernel image, write to the user-read-only code page,
execute from the kernel image, and read the other process's physical
data frame at its unmapped identity address. All four terminate the
offending session; the ordinary kernel timers and task probes still
run afterward. The QEMU trace shows nine system calls at x86 CPL3
(vector 0x80), followed by four CPL3 page faults (errors 5, 7, 5, 4).
ARM traces nine USR-to-SVC calls, three user data aborts and one user
prefetch abort. Tests verify the fault address and the distinction
between missing translations and denied access.

Both targets passed five Release boots and one Debug boot, plus an
extra traced boot each. All 108 hosted C99 tests pass, including the
new syscall, process, and mailbox cases. The core-only build,
clang-format and Doxygen pass; both freestanding images have no
unresolved symbols.

## Current boundary

This is a real initial protected user-mode execution and messaging
mechanism, not a fully general process scheduler. User sessions run
one at a time to exit/fault with IRQs masked; the existing preemptive
scheduler still operates on supervisor tasks. The mailbox is scalar
and nonblocking; blocking IPC, process scheduling/lifetime, a loader,
copy-in/copy-out for user buffers, comprehensive user exception handling
and execute-disable where supported remain separate work. The legacy
MMUs used here cannot enforce execute-disable on user data. The test
fixtures are controlled code, not a sandbox for arbitrary untrusted
binaries. No mandatory FS, UI, network, or MMU requirement is imposed
on the base kernel.
