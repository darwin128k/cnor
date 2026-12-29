/* Legacy 32-bit paging control. Requires a Pentium-compatible virtual CPU. */
.set argument_one, 4
.set cr0_pg, 0x80000000
.set cr0_wp, 0x00010000
.set cr4_pae, 0x00000020
.section .text,"ax"
.global cnor_x86_paging_enable_register
.type cnor_x86_paging_enable_register,@function
cnor_x86_paging_enable_register:
    mov %cr4, %eax
    and $~cr4_pae, %eax
    mov %eax, %cr4
    mov argument_one(%esp), %eax
    mov %eax, %cr3
    mov %cr0, %eax
    or $(cr0_pg | cr0_wp), %eax
    mov %eax, %cr0
    jmp 1f
1:
    ret
.size cnor_x86_paging_enable_register, .-cnor_x86_paging_enable_register
.global cnor_x86_paging_disable_register
.type cnor_x86_paging_disable_register,@function
cnor_x86_paging_disable_register:
    mov %cr0, %eax
    and $~cr0_pg, %eax
    mov %eax, %cr0
    jmp 1f
1:
    ret
.size cnor_x86_paging_disable_register, .-cnor_x86_paging_disable_register
.global cnor_x86_paging_invalidate
.type cnor_x86_paging_invalidate,@function
cnor_x86_paging_invalidate:
    mov argument_one(%esp), %eax
    invlpg (%eax)
    ret
.size cnor_x86_paging_invalidate, .-cnor_x86_paging_invalidate
.global cnor_x86_paging_switch_register
.type cnor_x86_paging_switch_register,@function
cnor_x86_paging_switch_register:
    mov argument_one(%esp), %eax
    mov %eax, %cr3
    ret
.size cnor_x86_paging_switch_register, .-cnor_x86_paging_switch_register
.section .note.GNU-stack,"",@progbits
