/* ARM926 precise supervisor data abort: retry only upon explicit resolution. */
.syntax unified
.arm
.set cpsr_mode_mask, 0x1f
.set cpsr_svc, 0x13
.set cpsr_user, 0x10
.set abort_frame_bytes, 56
.set abort_saved_pc, 52
.set abort_return_adjust, 8
.section .text,"ax",%progbits
.global cnor_arm_data_abort_entry
.type cnor_arm_data_abort_entry,%function
cnor_arm_data_abort_entry:
    sub lr, lr, #abort_return_adjust
    /* 14 words, preserving 8-byte stack alignment for the C policy. */
    stmdb sp!, {r0-r12, lr}
    mrs r0, spsr
    and r0, r0, #cpsr_mode_mask
    cmp r0, #cpsr_user
    beq user_fault
    cmp r0, #cpsr_svc
    bne stop
    mrc p15, 0, r0, c6, c0, 0
    mov r1, lr
    mrc p15, 0, r2, c5, c0, 0
    bl cnor_arm_data_abort_resume
    cmp r0, #0
    beq stop
    str r0, [sp, #abort_saved_pc]
    ldmia sp!, {r0-r12, pc}^
user_fault:
    mrc p15, 0, r0, c6, c0, 0
    mrc p15, 0, r1, c5, c0, 0
    bl cnor_arm_process_fault
    cmp r0, #0
    beq stop
    add sp, sp, #abort_frame_bytes
    b cnor_arm_process_return
stop:
    b stop
.size cnor_arm_data_abort_entry, .-cnor_arm_data_abort_entry

/* User prefetch aborts report the faulting PC via the banked return address. */
.set prefetch_return_adjust, 4
.global cnor_arm_prefetch_abort_entry
.type cnor_arm_prefetch_abort_entry,%function
cnor_arm_prefetch_abort_entry:
    sub lr, lr, #prefetch_return_adjust
    stmdb sp!, {r0-r12, lr}
    mrs r0, spsr
    and r0, r0, #cpsr_mode_mask
    cmp r0, #cpsr_user
    bne stop
    mov r0, lr
    mrc p15, 0, r1, c5, c0, 1
    bl cnor_arm_process_fault
    cmp r0, #0
    beq stop
    add sp, sp, #abort_frame_bytes
    b cnor_arm_process_return
.size cnor_arm_prefetch_abort_entry, .-cnor_arm_prefetch_abort_entry
.section .note.GNU-stack,"",%progbits
