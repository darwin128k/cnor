/* ARM926 precise supervisor data abort: retry only upon explicit resolution. */
.syntax unified
.arm
.set cpsr_mode_mask, 0x1f
.set cpsr_svc, 0x13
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
    cmp r0, #cpsr_svc
    bne stop
    mrc p15, 0, r0, c6, c0, 0
    mov r1, lr
    mrc p15, 0, r2, c5, c0, 0
    bl cnor_arm_data_abort_dispatch
    cmp r0, #0
    beq stop
    ldmia sp!, {r0-r12, pc}^
stop:
    b stop
.size cnor_arm_data_abort_entry, .-cnor_arm_data_abort_entry
.section .note.GNU-stack,"",%progbits
