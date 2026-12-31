# 0113: Run a program from a program

A command shell needs two things from the kernel: start this file, and tell me
when it is done. Until now only the kernel itself could create a process. A
process can now do both, for the programs that it was explicitly permitted.

## System calls

`cnor/sys/user/process/abi.h` defines four scalar calls:

| Call | Number | Result |
| --- | --- | --- |
| `RUN` | `0x120` | a token for the requested path |
| `WAIT` | `0x121` | returns once the program has ended |
| `STATUS` | `0x122` | live, exited, faulted, cancelled or failed |
| `COLLECT` | `0x123` | the exit code; releases the token |

A token belongs to one process and is never issued again. State and exit code
are separate calls, because every exit code is a valid 32-bit value.

`RUN` returns before the program exists. A missing or damaged file is therefore
not an error of `RUN`: the program ends in the state `failed`.

## Permission

A grant names one exact path, as for files, and carries the policy of the new
process. The kernel hands this policy to the code that creates the process. A
child inherits nothing from its parent, and a parent cannot pass on a right.

## Launcher

A running task may not change the task list of its scheduler, and the loader
needs an inactive address space. A system call therefore only records a request
in `cnor_sys_process_launch`. The kernel loop calls
`cnor_sys_process_launch_serve` before each scheduler step. It creates the
requested processes, cleans up the ended ones and wakes who waits for them.

The launcher has no heap: the caller owns a fixed number of jobs. How a process
gets its pages, stack and address space is the business of a callback, so the
launcher does not depend on a filesystem or a processor. The kernel starts its
first program through the same launcher.

## End of the parent

Programs do not outlive the process that launched them. Its detach operation
withdraws requests and drops finished records at once; the next `serve` cancels
what is still running, including everything further down the chain. A failed
cleanup keeps the job and is retried by the next call.

## Shared string copy

The checked copy of a user pathname was private to the file calls. It is now
`cnor_user_memory_string` in core, and both use it.

## Limits

- No arguments, no inherited files, no signal to a running child.
- All processes share the jobs of one launcher. A process that never collects
  its results keeps its jobs until it ends; there is no quota per process.
- Loading a program runs with interrupts masked, like a scheduler step.

## Verification

Fifteen hosted tests use the real processes, scheduler and system calls over a
simulated memory. They cover permission, foreign and stale tokens, waiting
before and after the end, faults, a failed start, a full launcher, nested
programs, the end of the parent and retried cleanup.

In QEMU the kernel starts a separately linked ELF from a mounted file. This
program is refused one path, runs a child and sleeps until it ends, runs a
damaged file and a program that faults, and exits while its last child is still
alive. The kernel then checks that this child was cancelled and that all
physical frames can be used again. Both boards report `program launch OK`.

- Linux: 475 CTest tests pass; Windows: 441 Meson tests pass. The tests of
  the sys project also pass with the address and undefined behaviour sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
