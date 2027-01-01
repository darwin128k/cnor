/* Multiboot v1 executable header and i386 loader entry. */
.set multiboot_header_magic, 0x1BADB002
.set multiboot_header_flags, 0x00000003
.set multiboot_header_checksum, -(multiboot_header_magic + multiboot_header_flags)
/* A test program asks for a larger one. */
.ifndef cnor_stack_size
.set cnor_stack_size, 16384
.endif
.set cnor_stack_alignment, 16
.set cnor_i386_call_padding, 8

.section .multiboot,"a"
.balign 4
.long multiboot_header_magic
.long multiboot_header_flags
.long multiboot_header_checksum

.section .bss,"aw",@nobits
.balign cnor_stack_alignment
cnor_stack_bottom:
.skip cnor_stack_size
cnor_stack_top:

.section .text,"ax"
.global cnor_multiboot_start
.type cnor_multiboot_start,@function
cnor_multiboot_start:
    cli
    cld
    mov $cnor_stack_top, %esp
    and $-cnor_stack_alignment, %esp
    sub $cnor_i386_call_padding, %esp
    push %ebx
    push %eax
    call cnor_qemu_entry
1:
    hlt
    jmp 1b
.size cnor_multiboot_start, .-cnor_multiboot_start
.section .note.GNU-stack,"",@progbits
