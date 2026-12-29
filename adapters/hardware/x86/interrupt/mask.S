/* Interrupt flag controls for supervisor code on the current CPU. */
.set interrupt_flag_shift, 9
.section .text,"ax"
.global cnor_x86_interrupt_enable
.type cnor_x86_interrupt_enable,@function
cnor_x86_interrupt_enable:
    sti
    ret
.size cnor_x86_interrupt_enable, .-cnor_x86_interrupt_enable
.global cnor_x86_interrupt_disable
.type cnor_x86_interrupt_disable,@function
cnor_x86_interrupt_disable:
    cli
    ret
.size cnor_x86_interrupt_disable, .-cnor_x86_interrupt_disable
.global cnor_x86_interrupt_enabled
.type cnor_x86_interrupt_enabled,@function
cnor_x86_interrupt_enabled:
    pushfl
    pop %eax
    shr $interrupt_flag_shift, %eax
    and $1, %eax
    ret
.size cnor_x86_interrupt_enabled, .-cnor_x86_interrupt_enabled
.global cnor_x86_irq_wait
.type cnor_x86_irq_wait,@function
cnor_x86_irq_wait:
    sti
    hlt
    cli
    ret
.size cnor_x86_irq_wait, .-cnor_x86_irq_wait
.section .note.GNU-stack,"",@progbits
