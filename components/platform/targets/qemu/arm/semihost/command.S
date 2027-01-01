/* QEMU-only command line of a guest. */
.syntax unified
.arm
.set sys_get_cmdline, 0x15
.set semihost_svc, 0x123456
.set block_bytes, 8
.section .text,"ax",%progbits
.global cnor_arm_semihost_command
.type cnor_arm_semihost_command,%function
cnor_arm_semihost_command:
    /* The block of the call: address and size of the buffer. */
    push {r0, r1}
    mov r1, sp
    mov r0, #sys_get_cmdline
    svc #semihost_svc
    add sp, sp, #block_bytes
    cmp r0, #0
    moveq r0, #1
    movne r0, #0
    bx lr
.size cnor_arm_semihost_command, .-cnor_arm_semihost_command
.section .note.GNU-stack,"",%progbits
