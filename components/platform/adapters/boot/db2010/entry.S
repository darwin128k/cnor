/* Direct prepared-RAM startup for the W810i DB2010 model. */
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
/* ARM926 DB2010 instruction TCM at zero, 64 KiB, enabled. */
.set itcm_enable_64k, 0x1d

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
.global cnor_db2010_start
.type cnor_db2010_start,%function
cnor_db2010_start:
    mrs r0, cpsr
    bic r0, r0, #cpsr_mode_mask
    orr r0, r0, #(cpsr_svc | cpsr_i | cpsr_f)
    msr cpsr_c, r0
    ldr sp, =svc_stack_top
    ldr r0, =cnor_db2010_bss_start
    ldr r1, =cnor_db2010_bss_end
    mov r2, #0
1:
    cmp r0, r1
    strlo r2, [r0], #word_bytes
    blo 1b
    mov r0, #itcm_enable_64k
    mcr p15, 0, r0, c9, c1, 1
    ldr r0, =irq_stack_top
    ldr r1, =abort_stack_top
    bl cnor_arm_vectors_install
    bl cnor_db2010_entry
2:
    b 2b
.size cnor_db2010_start, .-cnor_db2010_start
.ltorg
.section .note.GNU-stack,"",%progbits
