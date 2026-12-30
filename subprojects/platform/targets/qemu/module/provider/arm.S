/* Resolve the provider function from its own copied code bytes. */
.syntax unified
.arm
.section .text
.align 2
.global cnor_qemu_native_provider_callback
.hidden cnor_qemu_native_provider_callback
.hidden cnor_qemu_native_provider_read
.type cnor_qemu_native_provider_callback,%function
cnor_qemu_native_provider_callback:
    adr r3, 1f
    ldr r2, [r3]
    add r2, r3, r2
    str r2, [r0]
    bx lr
1:  .word cnor_qemu_native_provider_read-1b
.size cnor_qemu_native_provider_callback, .-cnor_qemu_native_provider_callback
.section .note.GNU-stack,""
