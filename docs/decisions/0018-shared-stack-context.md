# 0018 — Stackful task execution shared by x86 and ARM

The second CPU port reveals a common mechanism beyond scheduling policy:
task entry, suspension, return, terminal status and caller ownership are
the same even though the saved machine registers are different.

```text
             unchanged round-robin scheduler
                           |
                   stackful task lifecycle
                 prepare / switch callbacks
                     /              \
         x86 native context       ARM native context
         ESP + callee-saved       SP + callee-saved
                     \              /
              same portable task entry
```

The optional `cnor_stack_task` component owns the shared lifecycle. Its
backend has two explicit operations: prepare a native stack to invoke a
bootstrap continuation, and switch between opaque caller-owned native
contexts. The shared component never inspects the native register
layout. It preserves the existing YIELDED, BLOCKED, FINISHED and ERROR
semantics. The caller retains the task, stack, backend and distinct
native contexts and serializes transitions. A blocked task is resumed
only once its scheduler has delivered a wake.

The i386 backend retains its C ABI context frame, saving EBP, EBX, ESI,
EDI and the continuation via ESP. The ARM926 backend uses the ARM-state
AAPCS calling convention, saving r4–r11 and LR via SP, and installs an
8-byte-aligned initial stack. Its trampoline invokes the common
bootstrap. Both native trampolines stop if a terminal task unexpectedly
returns to them. No hosted threading or allocation service is required.

The prior native x86 task lifecycle implementation is removed rather
than copied; the x86 preemption wrapper now uses the common mechanism.
The round-robin scheduler and event/time policies are unchanged.
Both QEMU targets use the same test code in `targets/qemu/` for allocating
guarded physical stacks and verifying local variables and execution order.

## Verification

The common probe gives two tasks separate physical stack pages and
requires the exact A, B, A, B, A, B sequence before both terminate.
Each checks its local counter is on its own stack and survives
suspension. Stack canaries are checked and both pages are released.
ARM now reports `CNOR ARM: tasks OK`; x86 still reports every prior
marker, including actual timer preemption, event wake and timed sleep.

88 hosted tests pass (four new shared lifecycle tests); the fake
hosted backend only models terminal lifecycle transitions, never
pretends to switch real stacks. Five Release boots and one Debug boot
on each architecture pass, as do Doxygen, clang-format, and the base
build without task support. No undefined symbols remain in either ELF.

ARM tasks are cooperative with IRQs masked during context switching.
ARM timer-driven preemption, mode-specific user registers, protection
and native context switching across address spaces still require
separate backends. Only the x86 target currently exercises preemption.
