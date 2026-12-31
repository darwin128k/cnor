#include "targets/qemu/module/pages.h"
.section .bss,"aw",@nobits
.balign CNOR_QEMU_MODULE_PAGE_BYTES
.global cnor_qemu_module_arena
.global cnor_qemu_module_arena_end
cnor_qemu_module_arena:
.space CNOR_QEMU_MODULE_PAGE_BYTES * CNOR_QEMU_MODULE_PAGE_COUNT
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

.section .text,"ax",@progbits
.global cnor_qemu_module_try_write
.global cnor_qemu_module_write_instruction
.global cnor_qemu_module_write_continuation
.type cnor_qemu_module_try_write,@function
cnor_qemu_module_try_write:
    mov 4(%esp), %eax
    mov 8(%esp), %edx
cnor_qemu_module_write_instruction:
    movb %dl, (%eax)
cnor_qemu_module_write_continuation:
    ret
.size cnor_qemu_module_try_write, .-cnor_qemu_module_try_write
