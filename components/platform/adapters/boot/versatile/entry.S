/* Direct ELF startup for the configured ARM Versatile target. */
.syntax unified
.arm
.set cpsr_mode_mask, 0x1f
.set cpsr_svc, 0x13
.set cpsr_i, 0x80
.set cpsr_f, 0x40
/* A test program asks for a larger one. */
.ifndef svc_stack_bytes
.set svc_stack_bytes, 8192
.endif
.set irq_stack_bytes, 4096
.set abort_stack_bytes, 4096
.set word_bytes, 4

.section .bss,"aw",%nobits
.balign 8
irq_stack_bottom:
.space irq_stack_bytes
irq_stack_top:
.balign 8
abort_stack_bottom:
.space abort_stack_bytes
abort_stack_top:
.balign 8
svc_stack_bottom:
.space svc_stack_bytes
svc_stack_top:

.section .text.start,"ax",%progbits
.global cnor_arm_start
.type cnor_arm_start,%function
cnor_arm_start:
    mrs r0, cpsr
    bic r0, r0, #cpsr_mode_mask
    orr r0, r0, #(cpsr_svc | cpsr_i | cpsr_f)
    msr cpsr_c, r0
    ldr sp, =svc_stack_top
    ldr r0, =cnor_arm_bss_start
    ldr r1, =cnor_arm_bss_end
    mov r2, #0
1:
    cmp r0, r1
    strlo r2, [r0], #word_bytes
    blo 1b
    ldr r0, =irq_stack_top
    ldr r1, =abort_stack_top
    bl cnor_arm_vectors_install
    bl cnor_arm_versatile_entry
2:
    b 2b
.size cnor_arm_start, .-cnor_arm_start
.ltorg
.section .note.GNU-stack,"",%progbits
