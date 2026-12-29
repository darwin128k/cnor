.section .bss,"aw",@nobits
.balign 4096
.global cnor_qemu_module_arena
.global cnor_qemu_module_arena_end
cnor_qemu_module_arena:
.space 4096
cnor_qemu_module_arena_end:

.section .text,"ax",@progbits
.code32
.global cnor_qemu_module_control
.type cnor_qemu_module_control,@function
cnor_qemu_module_control:
    mov %cr0, %eax
    ret
.size cnor_qemu_module_control, .-cnor_qemu_module_control

.global cnor_qemu_module_sync
.type cnor_qemu_module_sync,@function
cnor_qemu_module_sync:
    push %ebx
    xor %eax, %eax
    cpuid
    pop %ebx
    ret
.size cnor_qemu_module_sync, .-cnor_qemu_module_sync

.section .note.GNU-stack,"",@progbits
