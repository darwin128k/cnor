/* Native timer and serial bridges; descriptor table is installed independently. */
.set cnor_x86_stack_alignment, 16
.set saved_cs, 36
.set privilege_mask, 3
.set kernel_data, 0x10
.set user_data, 0x23
.set call_padding, 12
/* Sources of adapters/hardware/x86/irq/register.h. */
.set timer_source, 0
.set serial_source, 4
.section .text,"ax"
.global cnor_x86_irq_timer_entry
.type cnor_x86_irq_timer_entry,@function
cnor_x86_irq_timer_entry:
    pusha
    mov $timer_source, %esi
    jmp irq
.size cnor_x86_irq_timer_entry, .-cnor_x86_irq_timer_entry

.global cnor_x86_irq_serial_entry
.type cnor_x86_irq_serial_entry,@function
cnor_x86_irq_serial_entry:
    pusha
    mov $serial_source, %esi

/* The interrupted registers are saved, so ESI carries the source: C keeps it. */
irq:
    testl $privilege_mask, saved_cs(%esp)
    jnz user_irq
    cld
    mov %esp, %ebx
    and $-cnor_x86_stack_alignment, %esp
    sub $call_padding, %esp
    push %esi
    call cnor_x86_irq_dispatch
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
    sub $call_padding, %esp
    push %esi
    call cnor_x86_irq_dispatch_user
    test %al, %al
    jz resume_user
    mov %ebx, (%esp)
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
.size cnor_x86_irq_serial_entry, .-cnor_x86_irq_serial_entry

.section .note.GNU-stack,"",@progbits
