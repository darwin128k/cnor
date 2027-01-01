/* Vectors of a test run: no exception is expected, each one ends the run.
   They take the place of adapters/hardware/arm/interrupt/entry.S. */
.syntax unified
.arm
.set vector_base, 0
.set vector_literal_offset, 24
.set vector_count, 16
.set word_bytes, 4
.set sctlr_alignment, 0x2
.set sctlr_high_vectors, 0x2000

.section .text,"ax",%progbits
.global cnor_arm_vectors_install
.type cnor_arm_vectors_install,%function
cnor_arm_vectors_install:
    ldr r0, =vectors
    mov r1, #vector_base
    mov r2, #vector_count
1:
    ldr r3, [r0], #word_bytes
    str r3, [r1], #word_bytes
    subs r2, r2, #1
    bne 1b
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #sctlr_high_vectors
    /* An access that only works on the host must not read wrong bytes silently. */
    orr r0, r0, #sctlr_alignment
    mcr p15, 0, r0, c1, c0, 0
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r0, c7, c5, 0
    bx lr
.size cnor_arm_vectors_install, .-cnor_arm_vectors_install

.balign 4
vectors:
    .rept 8
    ldr pc, [pc, #vector_literal_offset]
    .endr
    .rept 8
    .word fault
    .endr

fault:
    /* Every mode has its own stack pointer, and the run is over anyway. */
    ldr sp, =fault_stack_top
    bl cnor_arm_versatile_test_fault
2:
    b 2b
.ltorg

.section .bss,"aw",%nobits
.balign 8
.space 4096
fault_stack_top:
.section .note.GNU-stack,"",%progbits
