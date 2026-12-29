/* Ring-three C99 program startup and scalar syscall ABI. */
.set syscall_vector, 0x80
.set arg_number, 12
.set arg_first, 16
.set arg_second, 20
.set arg_value, 24
.section .text.start,"ax"
.global cnor_qemu_program_start
.type cnor_qemu_program_start,@function
cnor_qemu_program_start:
    call cnor_qemu_program_main
1:
    jmp 1b
.size cnor_qemu_program_start, .-cnor_qemu_program_start

.section .text,"ax"
.global cnor_qemu_program_call
.type cnor_qemu_program_call,@function
cnor_qemu_program_call:
    push %ebx
    push %edi
    mov arg_number(%esp), %eax
    mov arg_first(%esp), %ebx
    mov arg_second(%esp), %ecx
    mov arg_value(%esp), %edi
    int $syscall_vector
    mov %ebx, (%edi)
    pop %edi
    pop %ebx
    ret
.size cnor_qemu_program_call, .-cnor_qemu_program_call
.section .note.GNU-stack,"",@progbits
