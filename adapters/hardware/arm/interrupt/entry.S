/* ARMv5 native exception vectors and IRQ entry. */
.syntax unified
.arm
.set cpsr_mode_mask, 0x1f
.set cpsr_user, 0x10
.set cpsr_irq, 0x12
.set cpsr_svc, 0x13
.set cpsr_abort, 0x17
.set cpsr_i, 0x80
.set cpsr_f, 0x40
.set sctlr_high_vectors, 0x2000
.set vector_base, 0
.set vector_literal_offset, 24
.set word_bytes, 4
.set irq_return_adjust, 4
.set irq_scratch_bytes, 60
.set task_irq_frame_bytes, 64
.set task_irq_saved_lr, 60
.set irq_frame_words, 15
.set user_extra_bytes, 16
.set user_frame_bytes, 72
.set user_saved_flags, 56
.set user_saved_sp, 60
.set aapcs_align_mask, 7

.section .text,"ax",%progbits
.global cnor_arm_vectors_install
.type cnor_arm_vectors_install,%function
cnor_arm_vectors_install:
    mrs r3, cpsr
    mov r2, r1
    bic r1, r3, #cpsr_mode_mask
    orr r1, r1, #(cpsr_irq | cpsr_i | cpsr_f)
    msr cpsr_c, r1
    mov sp, r0
    bic r1, r3, #cpsr_mode_mask
    orr r1, r1, #(cpsr_abort | cpsr_i | cpsr_f)
    msr cpsr_c, r1
    mov sp, r2
    msr cpsr_c, r3

    ldr r0, =vectors
    ldr r1, =vectors_end
    mov r2, #vector_base
1:
    cmp r0, r1
    ldrlo r3, [r0], #word_bytes
    strlo r3, [r2], #word_bytes
    blo 1b
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #sctlr_high_vectors
    mcr p15, 0, r0, c1, c0, 0
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r0, c7, c5, 0
    bx lr
.size cnor_arm_vectors_install, .-cnor_arm_vectors_install

.balign 4
vectors:
    ldr pc, [pc, #vector_literal_offset]
    ldr pc, [pc, #vector_literal_offset]
    ldr pc, [pc, #vector_literal_offset]
    ldr pc, [pc, #vector_literal_offset]
    ldr pc, [pc, #vector_literal_offset]
    ldr pc, [pc, #vector_literal_offset]
    ldr pc, [pc, #vector_literal_offset]
    ldr pc, [pc, #vector_literal_offset]
    .word stop, stop, cnor_arm_process_trap_entry, cnor_arm_prefetch_abort_entry, cnor_arm_data_abort_entry, stop, irq_entry, stop
vectors_end:

.type irq_entry,%function
irq_entry:
    sub lr, lr, #irq_return_adjust
    sub sp, sp, #user_extra_bytes
    stmdb sp!, {r0-r12, lr}
    mrs r0, spsr
    and r1, r0, #cpsr_mode_mask
    cmp r1, #cpsr_user
    beq user_irq
    cmp r1, #cpsr_svc
    bne stop
    stmdb sp!, {r0}

    /* Release the banked IRQ stack before any suspendable C call. */
    mov r0, sp
    add sp, sp, #(irq_scratch_bytes + user_extra_bytes)
    mrs r1, cpsr
    bic r1, r1, #cpsr_mode_mask
    orr r1, r1, #(cpsr_svc | cpsr_i | cpsr_f)
    msr cpsr_c, r1

    /* Copy SPSR, interrupted general registers and PC onto the SVC task stack. */
    sub sp, sp, #task_irq_frame_bytes
    str lr, [sp, #task_irq_saved_lr]
    mov r1, sp
    mov r2, #irq_frame_words
3:
    ldr r3, [r0], #word_bytes
    str r3, [r1], #word_bytes
    subs r2, r2, #1
    bne 3b
    mov r4, sp
    bic sp, sp, #aapcs_align_mask
    bl cnor_arm_irq_dispatch

    /* Resume the same frame, restore SVC LR/SP, then exception-return in IRQ mode. */
    mov sp, r4
    ldr r2, [sp]
    add r1, sp, #word_bytes
    ldr lr, [sp, #task_irq_saved_lr]
    add sp, sp, #task_irq_frame_bytes
    mrs r0, cpsr
    bic r0, r0, #cpsr_mode_mask
    orr r0, r0, #(cpsr_irq | cpsr_i | cpsr_f)
    msr cpsr_c, r0
    msr spsr_cxsf, r2
    ldmia r1, {r0-r12, pc}^
user_irq:
    /* No supervisor stack switch: save the complete user frame on the IRQ stack. */
    str r0, [sp, #user_saved_flags]
    add r0, sp, #user_saved_sp
    stmia r0, {sp, lr}^
    nop
    mov r4, sp
    bl cnor_arm_irq_dispatch_user
    cmp r0, #0
    beq resume_user_irq
    mov r0, r4
    bl cnor_arm_process_interrupt
    cmp r0, #0
    bne suspend_user_irq
resume_user_irq:
    mov lr, r4
    ldr r0, [lr, #user_saved_flags]
    msr spsr_cxsf, r0
    add sp, r4, #user_frame_bytes
    ldmia lr, {r0-r12, pc}^
suspend_user_irq:
    add sp, r4, #user_frame_bytes
    b cnor_arm_process_return
.size irq_entry, .-irq_entry

.global cnor_arm_irq_enable
.type cnor_arm_irq_enable,%function
cnor_arm_irq_enable:
    mrs r0, cpsr
    bic r0, r0, #cpsr_i
    msr cpsr_c, r0
    bx lr
.size cnor_arm_irq_enable, .-cnor_arm_irq_enable

.global cnor_arm_irq_disable
.type cnor_arm_irq_disable,%function
cnor_arm_irq_disable:
    mrs r0, cpsr
    orr r0, r0, #cpsr_i
    msr cpsr_c, r0
    bx lr
.size cnor_arm_irq_disable, .-cnor_arm_irq_disable
/* Keep normal IRQs masked until the level-sensitive wake has arrived. */
.global cnor_arm_irq_wait
.type cnor_arm_irq_wait,%function
cnor_arm_irq_wait:
    mrs r0, cpsr
    mov r1, #0
    mcr p15, 0, r1, c7, c0, 4
    bic r1, r0, #cpsr_i
    msr cpsr_c, r1
    nop
    msr cpsr_c, r0
    bx lr
.size cnor_arm_irq_wait, .-cnor_arm_irq_wait

.global cnor_arm_irq_enabled
.type cnor_arm_irq_enabled,%function
cnor_arm_irq_enabled:
    mrs r0, cpsr
    tst r0, #cpsr_i
    moveq r0, #1
    movne r0, #0
    bx lr
.size cnor_arm_irq_enabled, .-cnor_arm_irq_enabled
stop:
    b stop
.ltorg
.section .note.GNU-stack,"",%progbits
