/* Native IRQ0 bridge; descriptor table is installed independently. */
.set cnor_x86_stack_alignment, 16
.section .text,"ax"
.global cnor_x86_irq0_entry
.type cnor_x86_irq0_entry,@function
cnor_x86_irq0_entry:
    pusha
    cld
    mov %esp, %ebx
    and $-cnor_x86_stack_alignment, %esp
    call cnor_x86_irq0_dispatch
    mov %ebx, %esp
    popa
    iret
.size cnor_x86_irq0_entry, .-cnor_x86_irq0_entry

.section .note.GNU-stack,"",@progbits
