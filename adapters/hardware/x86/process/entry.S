/* Ring-three execution with TSS-selected kernel stack and scalar INT ABI. */
.set user_code, 0x1b
.set user_data, 0x23
.set kernel_data, 0x10
.set user_flags, 0x2
.set arg_entry, 4
.set arg_stack, 8
.set saved_cs, 36
.set privilege_mask, 3
.set stack_alignment, 16
.set call_padding, 12
.section .bss,"aw",@nobits
.balign 4
supervisor_stack:
.long 0
.section .text,"ax"
.global cnor_x86_process_enter_native
.type cnor_x86_process_enter_native,@function
cnor_x86_process_enter_native:
    mov arg_entry(%esp), %eax
    mov arg_stack(%esp), %edx
    push %ebx
    push %esi
    push %edi
    push %ebp
    mov %esp, supervisor_stack
    push $user_data
    push %edx
    push $user_flags
    push $user_code
    push %eax
    mov $user_data, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    xor %eax, %eax
    xor %ebx, %ebx
    xor %ecx, %ecx
    xor %edx, %edx
    xor %esi, %esi
    xor %edi, %edi
    xor %ebp, %ebp
    iret
.size cnor_x86_process_enter_native, .-cnor_x86_process_enter_native

.global cnor_x86_process_trap_entry
.type cnor_x86_process_trap_entry,@function
cnor_x86_process_trap_entry:
    pusha
    testl $privilege_mask, saved_cs(%esp)
    jz stop
    mov $kernel_data, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    cld
    mov %esp, %ebx
    and $-stack_alignment, %esp
    sub $call_padding, %esp
    push %ebx
    call cnor_x86_process_dispatch
    test %al, %al
    jz cnor_x86_process_return
    mov %ebx, %esp
    mov $user_data, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    popa
    iret
.size cnor_x86_process_trap_entry, .-cnor_x86_process_trap_entry

.global cnor_x86_process_return
.type cnor_x86_process_return,@function
cnor_x86_process_return:
    cli
    mov $kernel_data, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov supervisor_stack, %esp
    test %esp, %esp
    jz stop
    movl $0, supervisor_stack
    pop %ebp
    pop %edi
    pop %esi
    pop %ebx
    ret
stop:
    cli
1:
    hlt
    jmp 1b
.size cnor_x86_process_return, .-cnor_x86_process_return
.section .note.GNU-stack,"",@progbits
