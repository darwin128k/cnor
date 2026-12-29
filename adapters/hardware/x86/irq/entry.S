/* The first i386 interrupt boundary: flat segments and one IRQ0 gate. */
.set cnor_x86_gdt_code, 0x00cf9a000000ffff
.set cnor_x86_gdt_data, 0x00cf92000000ffff
.set cnor_x86_code_selector, 8
.set cnor_x86_data_selector, 16
.set cnor_x86_idt_count, 256
.set cnor_x86_gate_bytes, 8
.set cnor_x86_irq0_vector, 32
.set cnor_x86_gate_offset, cnor_x86_irq0_vector * cnor_x86_gate_bytes
.set cnor_x86_gate_selector, 2
.set cnor_x86_gate_flags, 4
.set cnor_x86_gate_high, 6
.set cnor_x86_gate_interrupt, 0x8e00
.set cnor_x86_gate_half_bits, 16
.set cnor_x86_stack_alignment, 16

.section .rodata,"a"
.balign 8
cnor_x86_gdt:
.quad 0
.quad cnor_x86_gdt_code
.quad cnor_x86_gdt_data
cnor_x86_gdt_end:
cnor_x86_gdtr:
.word cnor_x86_gdt_end - cnor_x86_gdt - 1
.long cnor_x86_gdt
cnor_x86_idtr:
.word cnor_x86_idt_count * cnor_x86_gate_bytes - 1
.long cnor_x86_idt

.section .bss,"aw",@nobits
.balign 8
cnor_x86_idt:
.skip cnor_x86_idt_count * cnor_x86_gate_bytes

.section .text,"ax"
.global cnor_x86_irq0_prepare
.type cnor_x86_irq0_prepare,@function
cnor_x86_irq0_prepare:
    cli
    lgdt cnor_x86_gdtr
    ljmp $cnor_x86_code_selector, $1f
1:
    mov $cnor_x86_data_selector, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss
    mov $cnor_x86_irq0_entry, %eax
    mov %ax, cnor_x86_idt + cnor_x86_gate_offset
    movw $cnor_x86_code_selector, cnor_x86_idt + cnor_x86_gate_offset + cnor_x86_gate_selector
    movw $cnor_x86_gate_interrupt, cnor_x86_idt + cnor_x86_gate_offset + cnor_x86_gate_flags
    shr $cnor_x86_gate_half_bits, %eax
    mov %ax, cnor_x86_idt + cnor_x86_gate_offset + cnor_x86_gate_high
    lidt cnor_x86_idtr
    ret
.size cnor_x86_irq0_prepare, .-cnor_x86_irq0_prepare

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

.global cnor_x86_irq_wait
.type cnor_x86_irq_wait,@function
cnor_x86_irq_wait:
    sti
    hlt
    cli
    ret
.size cnor_x86_irq_wait, .-cnor_x86_irq_wait
.section .note.GNU-stack,"",@progbits
