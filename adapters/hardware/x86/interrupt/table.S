/* Shared flat GDT and supervisor interrupt-gate table. */
.set gdt_code, 0x00cf9a000000ffff
.set gdt_data, 0x00cf92000000ffff
.set gdt_user_code, 0x00cffa000000ffff
.set gdt_user_data, 0x00cff2000000ffff
.set tss_selector, 40
.set tss_bytes, 104
.set tss_esp0, 4
.set tss_ss0, 8
.set tss_iomap, 102
.set tss_access, 0x89
.set tss_base_low, 2
.set tss_base_middle, 4
.set tss_descriptor_access, 5
.set tss_base_high, 7
.set privilege_stack_bytes, 8192
.set code_selector, 8
.set data_selector, 16
.set idt_count, 256
.set gate_bytes, 8
.set gate_selector, 2
.set gate_flags, 4
.set gate_high, 6
.set gate_interrupt, 0x8e00
.set gate_user_interrupt, 0xee00
.set gate_half_bits, 16
.set argument_one, 4
.set argument_two, 8

.section .data,"aw"
.balign 8
cnor_x86_gdt:
.quad 0
.quad gdt_code
.quad gdt_data
.quad gdt_user_code
.quad gdt_user_data
tss_descriptor:
.quad 0
cnor_x86_gdt_end:
cnor_x86_gdtr:
.word cnor_x86_gdt_end - cnor_x86_gdt - 1
.long cnor_x86_gdt
cnor_x86_idtr:
.word idt_count * gate_bytes - 1
.long cnor_x86_idt

.section .bss,"aw",@nobits
.balign 8
cnor_x86_idt:
.skip idt_count * gate_bytes
.balign 16
tss:
.skip tss_bytes
.balign 16
privilege_stack:
.skip privilege_stack_bytes
privilege_stack_top:

.section .text,"ax"
.global cnor_x86_interrupt_prepare
.type cnor_x86_interrupt_prepare,@function
cnor_x86_interrupt_prepare:
    cli
    lgdt cnor_x86_gdtr
    ljmp $code_selector, $1f
1:
    mov $data_selector, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss
    lidt cnor_x86_idtr
    movl $privilege_stack_top, tss+tss_esp0
    movw $data_selector, tss+tss_ss0
    movw $tss_bytes, tss+tss_iomap
    movw $(tss_bytes - 1), tss_descriptor
    mov $tss, %eax
    movw %ax, tss_descriptor+tss_base_low
    shr $gate_half_bits, %eax
    movb %al, tss_descriptor+tss_base_middle
    movb %ah, tss_descriptor+tss_base_high
    movb $tss_access, tss_descriptor+tss_descriptor_access
    mov $tss_selector, %ax
    ltr %ax
    ret
.size cnor_x86_interrupt_prepare, .-cnor_x86_interrupt_prepare

.global cnor_x86_interrupt_gate
.type cnor_x86_interrupt_gate,@function
cnor_x86_interrupt_gate:
    mov $gate_interrupt, %ecx
    jmp install_gate
.size cnor_x86_interrupt_gate, .-cnor_x86_interrupt_gate

.global cnor_x86_interrupt_user_gate
.type cnor_x86_interrupt_user_gate,@function
cnor_x86_interrupt_user_gate:
    mov $gate_user_interrupt, %ecx
install_gate:
    mov argument_one(%esp), %edx
    cmp $idt_count, %edx
    jae 2f
    mov argument_two(%esp), %eax
    test %eax, %eax
    jz 2f
    mov %ax, cnor_x86_idt(,%edx,gate_bytes)
    movw $code_selector, cnor_x86_idt+gate_selector(,%edx,gate_bytes)
    movw %cx, cnor_x86_idt+gate_flags(,%edx,gate_bytes)
    shr $gate_half_bits, %eax
    mov %ax, cnor_x86_idt+gate_high(,%edx,gate_bytes)
    mov $1, %eax
    ret
2:
    xor %eax, %eax
    ret
.size cnor_x86_interrupt_user_gate, .-cnor_x86_interrupt_user_gate
.section .note.GNU-stack,"",@progbits
