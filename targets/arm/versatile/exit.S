/* QEMU-only ARM semihosting SYS_EXIT_EXTENDED. */
.syntax unified
.arm
.set sys_exit_extended, 0x20
.set application_exit, 0x20026
.set semihost_svc, 0x123456
.set exit_block_bytes, 8
.set exit_status_offset, 4
.section .text,"ax",%progbits
.global cnor_arm_semihost_exit
.type cnor_arm_semihost_exit,%function
cnor_arm_semihost_exit:
    sub sp, sp, #exit_block_bytes
    str r0, [sp, #exit_status_offset]
    ldr r0, =application_exit
    str r0, [sp]
    mov r1, sp
    mov r0, #sys_exit_extended
    svc #semihost_svc
1:
    b 1b
.size cnor_arm_semihost_exit, .-cnor_arm_semihost_exit
.ltorg
.section .note.GNU-stack,"",%progbits
