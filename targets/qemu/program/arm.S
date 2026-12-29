/* ARM user-mode C99 startup and scalar supervisor call ABI. */
.syntax unified
.arm
.section .text.start,"ax",%progbits
.global cnor_qemu_program_start
.type cnor_qemu_program_start,%function
cnor_qemu_program_start:
    bl cnor_qemu_program_main
1:
    b 1b
.size cnor_qemu_program_start, .-cnor_qemu_program_start

.section .text,"ax",%progbits
.global cnor_qemu_program_call
.type cnor_qemu_program_call,%function
cnor_qemu_program_call:
    swi 0
    str r1, [r3]
    bx lr
.size cnor_qemu_program_call, .-cnor_qemu_program_call
.section .note.GNU-stack,"",%progbits
