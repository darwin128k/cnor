# 0142: Run a native module task on its own stack

The task lease in 0139 already separates scheduler detachment from
retirement of caller-owned continuation storage. The staged resource
fixture in 0140 only returned scheduler outcomes from ordinary C calls.
Keep both, and compose the existing stackful task backend with the
existing module task registration in the optional platform fixture.

The independently linked native image installs a position-independent
stackful entry, resolved in the same manner as its other callbacks.
The entry invokes the borrowed resident yield operation and verifies a
volatile local value and its address on resumption. There are no new
imports in the container, no change to the format or public ABI, and
no architecture-specific code in the common probe. CMake selects the
ARM or x86 native context binding. It uses the same native context
switch as the ordinary kernel tasks. The exclusive test stack belongs
to the mapped resident image and contains a low-boundary canary.

The first load cycle registers the prepared context through the managed
module binding, requires one root reference, and runs its first real
stack interval. The local value's address must lie within the dedicated
stack. Ordinary module unload must be refused; attempting to detach or
release the suspended task must also report busy. On the second interval
the module's same stack frame resumes, checks its local value and returns.
The second load cycle instead cancels the suspended native context.
No further callback runs for the cancelled task.

In both cycles the resident scheduler must be idle after exact
registration removal, while the lease still keeps the executable image
live. The probe clears the native saved contexts and the private stack,
invalidates the stack task's entry and marks it terminal. A retired
resume returns an error, and the scheduler remains idle. Only then may
the module reference be released and ordinary image teardown proceed.
The previous logical and actual-IRQ proofs remain required. The smoke
runner additionally requires `module native stack task OK` on x86 and
ARM Versatile/PB.

This is cooperative single-CPU supervisor execution in QEMU with IRQs
masked during context switches; it does not prove asynchronous native
module preemption, SMP, a user-mode module sandbox or physical phone
operation. The DB2010 profile composes the same ARM stack probe without
adding a board IRQ route. No flash program or erase operations are used.

## Verification

- Unsigned and signed FAT32/VFS smoke boots on x86 and ARM Versatile/PB
  pass, including the mandatory native stack marker. Three further
  unsigned boots per architecture pass. Each native smoke runs both
  the completion and cancellation cycles.
- Negative control: initialize the module's stack local to an incorrect
  value. Both unsigned smoke runs fail before the stack task marker;
  restore the correct value and both pass again. The negative control is
  not part of the published fixture.
- Linux Release: 602/602 tests; native x86 and ARM: 74/74 each. Default
  smoke without dynamic modules passes on both. The DB2010 Memory Stick
  native module profile compiles; not executed on a DB2010 model or
  physical device.
- Doxygen, clang-format and namespace checks pass. Core, runtime contracts,
  LH, filesystem providers and the W810i repository are unchanged.
