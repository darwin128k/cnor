/* Native IRQ0 bridge; descriptor table is installed independently. */
.set cnor_x86_stack_alignment, 16
.set saved_cs, 36
.set privilege_mask, 3
.set kernel_data, 0x10
.set user_data, 0x23
.set call_padding, 12
.section .text,"ax"
.global cnor_x86_irq0_entry
.type cnor_x86_irq0_entry,@function
cnor_x86_irq0_entry:
    pusha
    testl $privilege_mask, saved_cs(%esp)
    jnz user_irq
    cld
    mov %esp, %ebx
    and $-cnor_x86_stack_alignment, %esp
    call cnor_x86_irq0_dispatch
    mov %ebx, %esp
    popa
    iret
user_irq:
    /* User IRQs use the trusted TSS stack; never suspend that shared stack. */
    mov $kernel_data, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    cld
    mov %esp, %ebx
    and $-cnor_x86_stack_alignment, %esp
    call cnor_x86_irq0_dispatch_user
    test %al, %al
    jz resume_user
    sub $call_padding, %esp
    push %ebx
    call cnor_x86_process_interrupt
    test %al, %al
    jnz cnor_x86_process_return
resume_user:
    mov %ebx, %esp
    mov $user_data, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    popa
    iret
.size cnor_x86_irq0_entry, .-cnor_x86_irq0_entry

.section .note.GNU-stack,"",@progbits
