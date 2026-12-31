/* Resolve the provider function from its own copied code bytes. */
.section .text
.globl cnor_qemu_native_provider_callback
.hidden cnor_qemu_native_provider_callback
.hidden cnor_qemu_native_provider_read
.type cnor_qemu_native_provider_callback,@function
cnor_qemu_native_provider_callback:
    call 1f
1:  popl %eax
    movl 4(%esp), %ecx
    leal cnor_qemu_native_provider_read-1b(%eax), %edx
    movl %edx, (%ecx)
    ret
.size cnor_qemu_native_provider_callback, .-cnor_qemu_native_provider_callback
.section .note.GNU-stack,"",@progbits
