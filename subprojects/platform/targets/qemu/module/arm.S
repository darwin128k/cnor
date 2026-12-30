#include "targets/qemu/module/pages.h"
.syntax unified
.arm

.section .bss,"aw",%nobits
.balign CNOR_QEMU_MODULE_PAGE_BYTES
.global cnor_qemu_module_arena
.global cnor_qemu_module_arena_end
cnor_qemu_module_arena:
.space CNOR_QEMU_MODULE_PAGE_BYTES * CNOR_QEMU_MODULE_PAGE_COUNT
cnor_qemu_module_arena_end:

.section .text,"ax",%progbits
.global cnor_qemu_module_control
.type cnor_qemu_module_control,%function
cnor_qemu_module_control:
    mrc p15, 0, r0, c1, c0, 0
    bx lr
.size cnor_qemu_module_control, .-cnor_qemu_module_control

.global cnor_qemu_module_sync
.type cnor_qemu_module_sync,%function
cnor_qemu_module_sync:
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r0, c7, c5, 0
    mcr p15, 0, r0, c7, c5, 4
    bx lr
.size cnor_qemu_module_sync, .-cnor_qemu_module_sync

.section .note.GNU-stack,"",%progbits

.section .text,"ax",%progbits
.global cnor_qemu_module_try_write
.global cnor_qemu_module_write_instruction
.global cnor_qemu_module_write_continuation
.type cnor_qemu_module_try_write,%function
cnor_qemu_module_try_write:
cnor_qemu_module_write_instruction:
    strb r1, [r0]
cnor_qemu_module_write_continuation:
    bx lr
.size cnor_qemu_module_try_write, .-cnor_qemu_module_try_write
