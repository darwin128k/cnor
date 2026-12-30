/* Position-independent ring-three fixture, copied into a user code page. */
#include "targets/qemu/memory/userlayout.h"
.set syscall_vector, 0x80
.section .rodata,"a"
.balign 4
.global cnor_qemu_user_code
.global cnor_qemu_user_code_end
cnor_qemu_user_code:
    mov $CNOR_QEMU_USER_DATA, %esi
    /* Verify an ordinary user stack write and read. */
    push %esi
    pop %edi
    cmp %esi, %edi
    jne fail
    mov CNOR_QEMU_USER_ROLE(%esi), %edi
    cmp $CNOR_QEMU_USER_READ_FAULT, %edi
    je read_fault
    cmp $CNOR_QEMU_USER_WRITE_FAULT, %edi
    je write_fault
    cmp $CNOR_QEMU_USER_EXEC_FAULT, %edi
    je exec_fault
    cmp $CNOR_QEMU_USER_A, %edi
    je send_first
    cmp $CNOR_QEMU_USER_B, %edi
    je receive_first
    cmp $CNOR_QEMU_USER_REPLY, %edi
    je receive_reply
    cmp $CNOR_QEMU_USER_BUSY_A, %edi
    je busy_a
    cmp $CNOR_QEMU_USER_BUSY_B, %edi
    je busy_b
    jmp fail
send_first:
    mov $CNOR_QEMU_USER_UNKNOWN, %eax
    int $syscall_vector
    cmp $CNOR_QEMU_USER_UNSUPPORTED, %eax
    jne fail
    /* The first process must not consume the second process's mailbox. */
    mov $CNOR_QEMU_USER_RECEIVE, %eax
    mov $CNOR_QEMU_USER_B, %ebx
    int $syscall_vector
    cmp $CNOR_QEMU_USER_DENIED, %eax
    jne fail
    mov $CNOR_QEMU_USER_SEND, %eax
    mov $CNOR_QEMU_USER_B, %ebx
    mov CNOR_QEMU_USER_PAYLOAD(%esi), %ecx
    int $syscall_vector
    cmp $CNOR_QEMU_USER_OK, %eax
    jne fail
    /* Retain private stack, registers and condition flags across a blocking wait. */
    pushl CNOR_QEMU_USER_PAYLOAD(%esi)
    mov CNOR_QEMU_USER_PAYLOAD(%esi), %edi
    mov $CNOR_QEMU_USER_WAIT, %eax
    mov $CNOR_QEMU_USER_A, %ebx
    cmp %edi, %edi
    int $syscall_vector
    jne fail
    cmp $CNOR_QEMU_USER_OK, %eax
    jne fail
    pop %edx
    cmp %edi, %edx
    jne fail
    cmp CNOR_QEMU_USER_PAYLOAD(%esi), %edi
    jne fail
    jmp receive_reply
receive_first:
    mov $CNOR_QEMU_USER_RECEIVE, %eax
    mov $CNOR_QEMU_USER_B, %ebx
    int $syscall_vector
    cmp $CNOR_QEMU_USER_OK, %eax
    jne fail
    mov %ebx, CNOR_QEMU_USER_RECEIVED(%esi)
    mov $CNOR_QEMU_USER_SEND, %eax
    mov $CNOR_QEMU_USER_A, %ebx
    mov CNOR_QEMU_USER_PAYLOAD(%esi), %ecx
    int $syscall_vector
    cmp $CNOR_QEMU_USER_OK, %eax
    jne fail
    pushl CNOR_QEMU_USER_PAYLOAD(%esi)
    mov CNOR_QEMU_USER_PAYLOAD(%esi), %edi
    mov $CNOR_QEMU_USER_YIELD, %eax
    cmp %edi, %edi
    int $syscall_vector
    jne fail
    cmp $CNOR_QEMU_USER_OK, %eax
    jne fail
    pop %edx
    cmp %edi, %edx
    jne fail
    cmp CNOR_QEMU_USER_PAYLOAD(%esi), %edi
    jne fail
    jmp success
receive_reply:
    mov $CNOR_QEMU_USER_RECEIVE, %eax
    mov $CNOR_QEMU_USER_A, %ebx
    int $syscall_vector
    cmp $CNOR_QEMU_USER_OK, %eax
    jne fail
    mov %ebx, CNOR_QEMU_USER_RECEIVED(%esi)
    jmp success
/* No syscalls in these rendezvous loops: only hardware IRQ can switch them. */
busy_a:
    mov $CNOR_QEMU_USER_SHARED, %edx
    mov CNOR_QEMU_USER_PAYLOAD(%esi), %edi
    push %edi
    movl $CNOR_QEMU_USER_PHASE_ONE, CNOR_QEMU_USER_FLAG_A(%edx)
2:
    cmpl $CNOR_QEMU_USER_PHASE_ONE, CNOR_QEMU_USER_FLAG_B(%edx)
    jb 2b
    movl $CNOR_QEMU_USER_PHASE_TWO, CNOR_QEMU_USER_FLAG_A(%edx)
3:
    cmpl $CNOR_QEMU_USER_PHASE_TWO, CNOR_QEMU_USER_FLAG_B(%edx)
    jne 3b
    jmp busy_check
busy_b:
    mov $CNOR_QEMU_USER_SHARED, %edx
    mov CNOR_QEMU_USER_PAYLOAD(%esi), %edi
    push %edi
    movl $CNOR_QEMU_USER_PHASE_ONE, CNOR_QEMU_USER_FLAG_B(%edx)
4:
    cmpl $CNOR_QEMU_USER_PHASE_TWO, CNOR_QEMU_USER_FLAG_A(%edx)
    jne 4b
    movl $CNOR_QEMU_USER_PHASE_TWO, CNOR_QEMU_USER_FLAG_B(%edx)
busy_check:
    pop %ebp
    cmp %edi, %ebp
    jne fail
    cmp CNOR_QEMU_USER_PAYLOAD(%esi), %edi
    jne fail
    jmp success
read_fault:
    mov CNOR_QEMU_USER_FAULT_ADDRESS(%esi), %eax
    mov (%eax), %ebx
    jmp fail
write_fault:
    mov CNOR_QEMU_USER_FAULT_ADDRESS(%esi), %eax
    movl $0, (%eax)
    jmp fail
exec_fault:
    mov CNOR_QEMU_USER_FAULT_ADDRESS(%esi), %eax
    jmp *%eax
success:
    mov $CNOR_QEMU_USER_SUCCESS, %ebx
    jmp exit
fail:
    mov $CNOR_QEMU_USER_FAILURE, %ebx
exit:
    mov $CNOR_QEMU_USER_EXIT, %eax
    int $syscall_vector
1:
    jmp 1b
cnor_qemu_user_code_end:
.section .note.GNU-stack,"",@progbits
