/* ARMv5 native exception vectors and IRQ entry. */
.syntax unified
.arm
.set cpsr_mode_mask, 0x1f
.set cpsr_irq, 0x12
.set cpsr_i, 0x80
.set cpsr_f, 0x40
.set sctlr_high_vectors, 0x2000
.set vector_base, 0
.set vector_literal_offset, 24
.set word_bytes, 4
.set irq_return_adjust, 4

.section .text,"ax",%progbits
.global cnor_arm_vectors_install
.type cnor_arm_vectors_install,%function
cnor_arm_vectors_install:
    mrs r3, cpsr
    bic r1, r3, #cpsr_mode_mask
    orr r1, r1, #(cpsr_irq | cpsr_i | cpsr_f)
    msr cpsr_c, r1
    mov sp, r0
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
    .word stop, stop, stop, stop, stop, stop, irq_entry, stop
vectors_end:

.type irq_entry,%function
irq_entry:
    sub lr, lr, #irq_return_adjust
    stmdb sp!, {r0-r12, lr}
    bl cnor_arm_irq_dispatch
    ldmia sp!, {r0-r12, pc}^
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
stop:
    b stop
.ltorg
.section .note.GNU-stack,"",%progbits
