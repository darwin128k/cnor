/* Cooperative i386 C ABI stack switch and first-entry frame. */
.set arg_one, 4
.set arg_two, 8
.set arg_three, 12
.set arg_four, 16
.set saved_register_bytes, 16
.set from_arg, arg_one + saved_register_bytes
.set to_arg, arg_two + saved_register_bytes
.set frame_bytes, 20
.set frame_edi, 0
.set frame_esi, 4
.set frame_ebx, 8
.set frame_ebp, 12
.set frame_return, 16
.set call_padding, 12

.section .text,"ax"
.global cnor_x86_context_switch
.type cnor_x86_context_switch,@function
cnor_x86_context_switch:
    push %ebp
    push %ebx
    push %esi
    push %edi
    mov from_arg(%esp), %eax
    mov to_arg(%esp), %edx
    mov %esp, (%eax)
    mov (%edx), %esp
    pop %edi
    pop %esi
    pop %ebx
    pop %ebp
    ret
.size cnor_x86_context_switch, .-cnor_x86_context_switch

.global cnor_x86_task_seed
.type cnor_x86_task_seed,@function
cnor_x86_task_seed:
    mov arg_two(%esp), %eax
    sub $frame_bytes, %eax
    mov arg_one(%esp), %edx
    mov %eax, (%edx)
    movl $0, frame_edi(%eax)
    mov arg_three(%esp), %edx
    mov %edx, frame_esi(%eax)
    mov arg_four(%esp), %edx
    mov %edx, frame_ebx(%eax)
    movl $0, frame_ebp(%eax)
    movl $task_trampoline, frame_return(%eax)
    ret
.size cnor_x86_task_seed, .-cnor_x86_task_seed

.type task_trampoline,@function
task_trampoline:
    cld
    sub $call_padding, %esp
    push %ebx
    call *%esi
    cli
1:
    hlt
    jmp 1b
.size task_trampoline, .-task_trampoline
.section .note.GNU-stack,"",@progbits
