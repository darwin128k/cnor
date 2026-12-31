/* QEMU Versatile/PB NOR startup: execute text in flash, initialize RAM only. */
.syntax unified
.arm
.section .text.start,"ax",%progbits
.global cnor_arm_versatile_xip_start
.type cnor_arm_versatile_xip_start,%function
cnor_arm_versatile_xip_start:
    msr cpsr_c, #0xd3
    ldr sp, =cnor_arm_versatile_xip_stack_top
    ldr r0, =cnor_arm_versatile_xip_data_load
    ldr r1, =cnor_arm_versatile_xip_data_start
    ldr r2, =cnor_arm_versatile_xip_data_end
1:
    cmp r1, r2
    ldrlo r3, [r0], #4
    strlo r3, [r1], #4
    blo 1b
    ldr r1, =cnor_arm_versatile_xip_bss_start
    ldr r2, =cnor_arm_versatile_xip_bss_end
    mov r3, #0
2:
    cmp r1, r2
    strlo r3, [r1], #4
    blo 2b
    bl cnor_arm_versatile_xip_entry
3:
    b 3b
.size cnor_arm_versatile_xip_start, .-cnor_arm_versatile_xip_start
.ltorg

.section .text,"ax",%progbits
.global cnor_arm_versatile_xip_pc
.type cnor_arm_versatile_xip_pc,%function
cnor_arm_versatile_xip_pc:
    mov r0, pc
    bx lr
.size cnor_arm_versatile_xip_pc, .-cnor_arm_versatile_xip_pc

.section .xip_probe,"a",%progbits
.global cnor_arm_versatile_xip_probe
cnor_arm_versatile_xip_probe:
    .ascii "CNOR"
.section .note.GNU-stack,"",%progbits
