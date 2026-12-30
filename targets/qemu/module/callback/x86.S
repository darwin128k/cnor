/* Position-independent function addresses in the copied native payload. */
.section .text
.globl cnor_qemu_native_driver_callbacks
.hidden cnor_qemu_native_driver_callbacks
.hidden cnor_qemu_native_driver_probe
.hidden cnor_qemu_native_driver_remove
.type cnor_qemu_native_driver_callbacks,@function
cnor_qemu_native_driver_callbacks:
    call 1f
1:  popl %eax
    movl 4(%esp), %ecx
    leal cnor_qemu_native_driver_probe-1b(%eax), %edx
    movl %edx, (%ecx)
    movl 8(%esp), %ecx
    leal cnor_qemu_native_driver_remove-1b(%eax), %edx
    movl %edx, (%ecx)
    ret
.size cnor_qemu_native_driver_callbacks, .-cnor_qemu_native_driver_callbacks
.section .note.GNU-stack,""
