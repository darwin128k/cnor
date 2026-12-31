/* i386 cdecl I/O primitives. Only this hardware backend executes in/out. */
.set cnor_i386_argument_one, 4
.set cnor_i386_argument_two, 8
.section .text,"ax"
.global cnor_x86_port_read8
.type cnor_x86_port_read8,@function
cnor_x86_port_read8:
    mov cnor_i386_argument_one(%esp), %dx
    xor %eax, %eax
    in %dx, %al
    ret
.size cnor_x86_port_read8, .-cnor_x86_port_read8

.global cnor_x86_port_write8
.type cnor_x86_port_write8,@function
cnor_x86_port_write8:
    mov cnor_i386_argument_one(%esp), %dx
    mov cnor_i386_argument_two(%esp), %al
    out %al, %dx
    ret
.size cnor_x86_port_write8, .-cnor_x86_port_write8
.global cnor_x86_port_read16
.type cnor_x86_port_read16,@function
cnor_x86_port_read16:
    mov cnor_i386_argument_one(%esp), %dx
    xor %eax, %eax
    in %dx, %ax
    ret
.size cnor_x86_port_read16, .-cnor_x86_port_read16

.global cnor_x86_port_write16
.type cnor_x86_port_write16,@function
cnor_x86_port_write16:
    mov cnor_i386_argument_one(%esp), %dx
    mov cnor_i386_argument_two(%esp), %ax
    out %ax, %dx
    ret
.size cnor_x86_port_write16, .-cnor_x86_port_write16
.global cnor_x86_port_write32
.type cnor_x86_port_write32,@function
cnor_x86_port_write32:
    mov cnor_i386_argument_one(%esp), %dx
    mov cnor_i386_argument_two(%esp), %eax
    out %eax, %dx
    ret
.size cnor_x86_port_write32, .-cnor_x86_port_write32
.section .note.GNU-stack,"",@progbits
