# 0020 — The same waiting and timed-sleep probes on ARM and x86

The portable scheduler, preemption, event and deadline contracts already
implement sleeping tasks. The remaining architectural boundary is how
an idle CPU waits for a new interrupt without losing a pending wake.

```text
        shared wait / timed-sleep task probes
                         |
     same scheduler, events, preemption and deadlines
                         |
           no ready task; IRQ delivery masked
                         |
               native idle operation
                 /               \
         x86 STI / HLT       ARM926 CP15 WFI
                 \               /
             real timer interrupt
                         |
        post-acknowledgment notification
                         |
                masked scheduler resumes
```

The optional idle callback contract enters and returns with normal IRQ
delivery masked; an idle operation may return spuriously. The caller
must recheck the run queue. The x86 backend retains STI/HLT/CLI, isolated
in the native interrupt-mask adapter rather than the PIC controller.
The new ARM926 implementation executes CP15 wait-for-interrupt with IRQ
delivery still masked, then enables pending delivery and restores the
mask before returning. The [ARM926EJ-S Technical Reference Manual,
sections 2.4 and 12.1](https://ww1.microchip.com/downloads/en/DeviceDoc/ARM_926EJS_TRM.pdf)
describes the CP15 operation and low-power wake behavior.

An already asserted IRQ must not be lost at idle entry. The ARM
startup diagnostic deliberately waits until the PL190 reports its
selected IRQ pending while CPU delivery is masked, then executes
the same idle boundary. The test verifies a real delivered timer
notification and the restored mask. This one deliberate diagnostic
poll is not how the ordinary scheduler waits. The remaining clock
test and normal waiting/sleeping tasks use the idle operation.

## One set of tests

Task, preemption, event and sleep test compositions now live under
`targets/qemu/`. Each board owns a small runtime binding with its
native context storage, stack/mask operations, acknowledged IRQ hook
and idle callback. Previously duplicated board-specific task test
wrappers have been removed, not copied. The portable core, scheduler,
preemption, event and deadline implementations are unchanged.

The same wait probe checks an early sticky notification, a blocked
peer woken by another task, the all-waiting result distinct from idle,
and a real timer IRQ waking the last blocked task. The same sleep
probe arms two tasks for four and eight logical timer notifications,
checks expiration and completion order, and releases their stacks.
No blocked task polls a condition. A spurious idle return causes
the common probe to recheck state; bounded test iterations avoid
accepting a missing notification as success.

## Verification

92 hosted tests pass. Five Release and one Debug boot pass on each
architecture. An additional ARM run with instruction-counted virtual
time succeeds; its native instruction/exception trace shows CP15 WFI
and repeated IRQ returns immediately after enabling pending delivery.
Doxygen, formatting, the base kernel build and both ELF undefined
symbol checks pass. Both processors run the same task tests, ending
with their respective wait/wake and timed sleep success markers.

This proves the initial single-CPU supervisor-mode task/time mechanisms
on the two QEMU architectures. It does not claim a calibrated wall clock,
real W810i hardware support, native ARM MMU mappings or full exception
coverage. User-mode processes, filesystems and graphical interfaces
remain separate later components.
