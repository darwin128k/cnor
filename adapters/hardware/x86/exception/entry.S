/* Synchronous supervisor exceptions: preserve registers and native continuation. */
.set pusha_bytes, 32
.set error_bytes, 4
.set fault_error, pusha_bytes
.set fault_eip, pusha_bytes + error_bytes
.set fault_cs, fault_eip + 4
.set privilege_mask, 3
.set kernel_data, 0x10
.set trap_eip, pusha_bytes
.set trap_cs, pusha_bytes + 4
.set stack_alignment, 16
.set fault_call_padding, 4
.set trap_call_padding, 8

.section .text,"ax"
.global cnor_x86_page_fault_entry
.type cnor_x86_page_fault_entry,@function
cnor_x86_page_fault_entry:
    pusha
    cld
    testl $privilege_mask, fault_cs(%esp)
    jnz user_fault
    mov %cr2, %eax
    mov %esp, %ebx
    and $-stack_alignment, %esp
    sub $fault_call_padding, %esp
    push fault_error(%ebx)
    push fault_eip(%ebx)
    push %eax
    call cnor_x86_page_fault_resume
    test %eax, %eax
    jz stop_exception
    mov %eax, fault_eip(%ebx)
    mov %ebx, %esp
    popa
    add $error_bytes, %esp
    iret
user_fault:
    mov $kernel_data, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %cr2, %eax
    mov %esp, %ebx
    and $-stack_alignment, %esp
    sub $trap_call_padding, %esp
    push fault_error(%ebx)
    push %eax
    call cnor_x86_process_fault
    test %al, %al
    jz stop_exception
    jmp cnor_x86_process_return
.size cnor_x86_page_fault_entry, .-cnor_x86_page_fault_entry

.global cnor_x86_breakpoint_entry
.type cnor_x86_breakpoint_entry,@function
cnor_x86_breakpoint_entry:
    pusha
    cld
    mov %esp, %ebx
    and $-stack_alignment, %esp
    sub $trap_call_padding, %esp
    push trap_cs(%ebx)
    push trap_eip(%ebx)
    call cnor_x86_breakpoint_dispatch
    test %al, %al
    jz stop_exception
    mov %ebx, %esp
    popa
    iret
.size cnor_x86_breakpoint_entry, .-cnor_x86_breakpoint_entry

stop_exception:
    cli
1:
    hlt
    jmp 1b

.global cnor_x86_breakpoint_probe
.type cnor_x86_breakpoint_probe,@function
cnor_x86_breakpoint_probe:
    int3
    ret
.size cnor_x86_breakpoint_probe, .-cnor_x86_breakpoint_probe
.section .note.GNU-stack,"",@progbits
