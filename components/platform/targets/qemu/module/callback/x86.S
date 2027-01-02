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


.section .text
.globl cnor_qemu_native_work_callbacks
.hidden cnor_qemu_native_work_callbacks
.hidden cnor_qemu_native_work_irq
.hidden cnor_qemu_native_work_timer
.hidden cnor_qemu_native_work_deadline
.hidden cnor_qemu_native_work_task
.type cnor_qemu_native_work_callbacks,@function
cnor_qemu_native_work_callbacks:
    call 2f
2:  popl %eax
    movl 4(%esp), %ecx
    leal cnor_qemu_native_work_irq-2b(%eax), %edx
    movl %edx, (%ecx)
    movl 8(%esp), %ecx
    leal cnor_qemu_native_work_timer-2b(%eax), %edx
    movl %edx, (%ecx)
    movl 12(%esp), %ecx
    leal cnor_qemu_native_work_deadline-2b(%eax), %edx
    movl %edx, (%ecx)
    movl 16(%esp), %ecx
    leal cnor_qemu_native_work_task-2b(%eax), %edx
    movl %edx, (%ecx)
    ret
.size cnor_qemu_native_work_callbacks, .-cnor_qemu_native_work_callbacks
.section .note.GNU-stack,""

.section .text
.globl cnor_qemu_native_stack_callback
.hidden cnor_qemu_native_stack_callback
.hidden cnor_qemu_native_stack_entry
.type cnor_qemu_native_stack_callback,@function
cnor_qemu_native_stack_callback:
    call 3f
3:  popl %eax
    movl 4(%esp), %ecx
    leal cnor_qemu_native_stack_entry-3b(%eax), %edx
    movl %edx, (%ecx)
    ret
.size cnor_qemu_native_stack_callback, .-cnor_qemu_native_stack_callback
