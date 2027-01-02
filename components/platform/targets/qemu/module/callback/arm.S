/* Position-independent function addresses in the copied native payload. */
.syntax unified
.arm
.section .text
.align 2
.global cnor_qemu_native_driver_callbacks
.hidden cnor_qemu_native_driver_callbacks
.hidden cnor_qemu_native_driver_probe
.hidden cnor_qemu_native_driver_remove
.type cnor_qemu_native_driver_callbacks,%function
cnor_qemu_native_driver_callbacks:
    adr r3, 1f
    ldr r2, [r3]
    add r2, r3, r2
    str r2, [r0]
    ldr r2, [r3, #4]
    add r2, r3, r2
    str r2, [r1]
    bx lr
1:  .word cnor_qemu_native_driver_probe-1b
    .word cnor_qemu_native_driver_remove-1b
.size cnor_qemu_native_driver_callbacks, .-cnor_qemu_native_driver_callbacks

.align 2
.section .text
.global cnor_qemu_native_work_callbacks
.hidden cnor_qemu_native_work_callbacks
.hidden cnor_qemu_native_work_irq
.hidden cnor_qemu_native_work_timer
.hidden cnor_qemu_native_work_deadline
.hidden cnor_qemu_native_work_task
.type cnor_qemu_native_work_callbacks,%function
cnor_qemu_native_work_callbacks:
    push {r4, lr}
    adr r12, 2f
    ldr r4, [r12]
    add r4, r12, r4
    str r4, [r0]
    ldr r4, [r12, #4]
    add r4, r12, r4
    str r4, [r1]
    ldr r4, [r12, #8]
    add r4, r12, r4
    str r4, [r2]
    ldr r4, [r12, #12]
    add r4, r12, r4
    str r4, [r3]
    pop {r4, pc}
2:  .word cnor_qemu_native_work_irq-2b
    .word cnor_qemu_native_work_timer-2b
    .word cnor_qemu_native_work_deadline-2b
    .word cnor_qemu_native_work_task-2b
.size cnor_qemu_native_work_callbacks, .-cnor_qemu_native_work_callbacks

.section .note.GNU-stack,""

.section .text
.align 2
.global cnor_qemu_native_stack_callback
.hidden cnor_qemu_native_stack_callback
.hidden cnor_qemu_native_stack_entry
.type cnor_qemu_native_stack_callback,%function
cnor_qemu_native_stack_callback:
    adr r1, 3f
    ldr r2, [r1]
    add r2, r1, r2
    str r2, [r0]
    bx lr
3:  .word cnor_qemu_native_stack_entry-3b
.size cnor_qemu_native_stack_callback, .-cnor_qemu_native_stack_callback
