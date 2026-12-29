/* Position-independent ARM user-mode fixture, copied into a user code page. */
#include "targets/qemu/memory/userlayout.h"
.syntax unified
.arm
.section .rodata,"a",%progbits
.balign 4
.global cnor_qemu_user_code
.global cnor_qemu_user_code_end
cnor_qemu_user_code:
    ldr r4, =CNOR_QEMU_USER_DATA
    stmdb sp!, {r4}
    ldmia sp!, {r5}
    cmp r4, r5
    bne fail
    ldr r5, [r4, #CNOR_QEMU_USER_ROLE]
    cmp r5, #CNOR_QEMU_USER_READ_FAULT
    beq read_fault
    cmp r5, #CNOR_QEMU_USER_WRITE_FAULT
    beq write_fault
    cmp r5, #CNOR_QEMU_USER_EXEC_FAULT
    beq exec_fault
    cmp r5, #CNOR_QEMU_USER_A
    beq send_first
    cmp r5, #CNOR_QEMU_USER_B
    beq receive_first
    cmp r5, #CNOR_QEMU_USER_REPLY
    beq receive_reply
    cmp r5, #CNOR_QEMU_USER_BUSY_A
    beq busy_a
    cmp r5, #CNOR_QEMU_USER_BUSY_B
    beq busy_b
    b fail
send_first:
    mov r0, #CNOR_QEMU_USER_UNKNOWN
    swi 0
    cmp r0, #CNOR_QEMU_USER_UNSUPPORTED
    bne fail
    mov r0, #CNOR_QEMU_USER_RECEIVE
    mov r1, #CNOR_QEMU_USER_B
    swi 0
    cmp r0, #CNOR_QEMU_USER_DENIED
    bne fail
    mov r0, #CNOR_QEMU_USER_SEND
    mov r1, #CNOR_QEMU_USER_B
    ldr r2, [r4, #CNOR_QEMU_USER_PAYLOAD]
    swi 0
    cmp r0, #CNOR_QEMU_USER_OK
    bne fail
    ldr r6, [r4, #CNOR_QEMU_USER_PAYLOAD]
    stmdb sp!, {r6}
    mov r0, #CNOR_QEMU_USER_WAIT
    mov r1, #CNOR_QEMU_USER_A
    cmp r6, r6
    swi 0
    bne fail
    cmp r0, #CNOR_QEMU_USER_OK
    bne fail
    ldmia sp!, {r7}
    cmp r6, r7
    bne fail
    ldr r7, [r4, #CNOR_QEMU_USER_PAYLOAD]
    cmp r6, r7
    bne fail
    b receive_reply
receive_first:
    mov r0, #CNOR_QEMU_USER_RECEIVE
    mov r1, #CNOR_QEMU_USER_B
    swi 0
    cmp r0, #CNOR_QEMU_USER_OK
    bne fail
    str r1, [r4, #CNOR_QEMU_USER_RECEIVED]
    mov r0, #CNOR_QEMU_USER_SEND
    mov r1, #CNOR_QEMU_USER_A
    ldr r2, [r4, #CNOR_QEMU_USER_PAYLOAD]
    swi 0
    cmp r0, #CNOR_QEMU_USER_OK
    bne fail
    ldr r6, [r4, #CNOR_QEMU_USER_PAYLOAD]
    stmdb sp!, {r6}
    mov r0, #CNOR_QEMU_USER_YIELD
    cmp r6, r6
    swi 0
    bne fail
    cmp r0, #CNOR_QEMU_USER_OK
    bne fail
    ldmia sp!, {r7}
    cmp r6, r7
    bne fail
    ldr r7, [r4, #CNOR_QEMU_USER_PAYLOAD]
    cmp r6, r7
    bne fail
    b success
receive_reply:
    mov r0, #CNOR_QEMU_USER_RECEIVE
    mov r1, #CNOR_QEMU_USER_A
    swi 0
    cmp r0, #CNOR_QEMU_USER_OK
    bne fail
    str r1, [r4, #CNOR_QEMU_USER_RECEIVED]
    b success
/* No syscalls in these rendezvous loops: only hardware IRQ can switch them. */
busy_a:
    ldr r6, =CNOR_QEMU_USER_SHARED
    ldr r7, [r4, #CNOR_QEMU_USER_PAYLOAD]
    stmdb sp!, {r7}
    mov r8, #CNOR_QEMU_USER_PHASE_ONE
    str r8, [r6, #CNOR_QEMU_USER_FLAG_A]
2:
    ldr r8, [r6, #CNOR_QEMU_USER_FLAG_B]
    cmp r8, #CNOR_QEMU_USER_PHASE_ONE
    blo 2b
    mov r8, #CNOR_QEMU_USER_PHASE_TWO
    str r8, [r6, #CNOR_QEMU_USER_FLAG_A]
3:
    ldr r8, [r6, #CNOR_QEMU_USER_FLAG_B]
    cmp r8, #CNOR_QEMU_USER_PHASE_TWO
    bne 3b
    b busy_check
busy_b:
    ldr r6, =CNOR_QEMU_USER_SHARED
    ldr r7, [r4, #CNOR_QEMU_USER_PAYLOAD]
    stmdb sp!, {r7}
    mov r8, #CNOR_QEMU_USER_PHASE_ONE
    str r8, [r6, #CNOR_QEMU_USER_FLAG_B]
4:
    ldr r8, [r6, #CNOR_QEMU_USER_FLAG_A]
    cmp r8, #CNOR_QEMU_USER_PHASE_TWO
    bne 4b
    mov r8, #CNOR_QEMU_USER_PHASE_TWO
    str r8, [r6, #CNOR_QEMU_USER_FLAG_B]
busy_check:
    ldmia sp!, {r9}
    cmp r7, r9
    bne fail
    ldr r9, [r4, #CNOR_QEMU_USER_PAYLOAD]
    cmp r7, r9
    bne fail
    b success
read_fault:
    ldr r0, [r4, #CNOR_QEMU_USER_FAULT_ADDRESS]
    ldr r1, [r0]
    b fail
write_fault:
    ldr r0, [r4, #CNOR_QEMU_USER_FAULT_ADDRESS]
    mov r1, #0
    str r1, [r0]
    b fail
exec_fault:
    ldr r0, [r4, #CNOR_QEMU_USER_FAULT_ADDRESS]
    bx r0
    b fail
success:
    mov r1, #CNOR_QEMU_USER_SUCCESS
    b exit
fail:
    mov r1, #CNOR_QEMU_USER_FAILURE
exit:
    mov r0, #CNOR_QEMU_USER_EXIT
    swi 0
1:
    b 1b
.ltorg
cnor_qemu_user_code_end:
.section .note.GNU-stack,"",%progbits
