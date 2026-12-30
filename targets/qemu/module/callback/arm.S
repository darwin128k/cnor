/* Position-independent function addresses in the copied native payload. */
.syntax unified
.arm
.section .text
.align 2
.global cnor_qemu_native_driver_callbacks
.hidden cnor_qemu_native_driver_callbacks
.hidden cnor_qemu_native_driver_probe
.hidden cnor_qemu_native_driver_remove
.type cnor_qemu_native_driver_callbacks,%function
cnor_qemu_native_driver_callbacks:
    adr r3, 1f
    ldr r2, [r3]
    add r2, r3, r2
    str r2, [r0]
    ldr r2, [r3, #4]
    add r2, r3, r2
    str r2, [r1]
    bx lr
1:  .word cnor_qemu_native_driver_probe-1b
    .word cnor_qemu_native_driver_remove-1b
.size cnor_qemu_native_driver_callbacks, .-cnor_qemu_native_driver_callbacks
.section .note.GNU-stack,""
