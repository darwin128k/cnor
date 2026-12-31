/* ARMv5 user-mode execution, supervisor call and return boundary. */
.syntax unified
.arm
.set cpsr_mode_mask, 0x1f
.set cpsr_user, 0x10
.set cpsr_system, 0x1f
.set cpsr_svc, 0x13
.set cpsr_i, 0x80
.set cpsr_f, 0x40
.set saved_flags, 56
.set saved_sp, 60
.set saved_lr, 64
.set extra_bytes, 16
.set frame_bytes, 72
.section .bss,"aw",%nobits
.balign 4
supervisor_stack:
.word 0
.section .text,"ax",%progbits
.global cnor_arm_process_enter_native
.type cnor_arm_process_enter_native,%function
cnor_arm_process_enter_native:
    /* Ten words retain 8-byte alignment; r12 is only padding. */
    stmdb sp!, {r4-r12, lr}
    ldr r2, =supervisor_stack
    str sp, [r2]
    /* r0 addresses the saved trusted frame in the shared kernel mapping. */
    ldr r1, [r0, #saved_sp]
    ldr r2, [r0, #saved_lr]
    mov r3, #(cpsr_system | cpsr_i | cpsr_f)
    msr cpsr_c, r3
    mov sp, r1
    mov lr, r2
    mov r3, #(cpsr_svc | cpsr_i | cpsr_f)
    msr cpsr_c, r3
    ldr r1, [r0, #saved_flags]
    msr spsr_cxsf, r1
    ldmia r0, {r0-r12, pc}^
.size cnor_arm_process_enter_native, .-cnor_arm_process_enter_native

.global cnor_arm_process_trap_entry
.type cnor_arm_process_trap_entry,%function
cnor_arm_process_trap_entry:
    sub sp, sp, #extra_bytes
    stmdb sp!, {r0-r12, lr}
    mrs r0, spsr
    str r0, [sp, #saved_flags]
    and r0, r0, #cpsr_mode_mask
    cmp r0, #cpsr_user
    bne stop
    add r0, sp, #saved_sp
    stmia r0, {sp, lr}^
    nop
    mov r0, sp
    bl cnor_arm_process_dispatch
    cmp r0, #0
    beq cnor_arm_process_return
    mov lr, sp
    add sp, sp, #frame_bytes
    ldmia lr, {r0-r12, pc}^
.size cnor_arm_process_trap_entry, .-cnor_arm_process_trap_entry

.global cnor_arm_process_return
.type cnor_arm_process_return,%function
cnor_arm_process_return:
    mov r0, #(cpsr_svc | cpsr_i | cpsr_f)
    msr cpsr_c, r0
    ldr r1, =supervisor_stack
    ldr r0, [r1]
    cmp r0, #0
    beq stop
    mov sp, r0
    mov r0, #0
    str r0, [r1]
    ldmia sp!, {r4-r12, pc}
stop:
    b stop
.size cnor_arm_process_return, .-cnor_arm_process_return
.ltorg
.section .note.GNU-stack,"",%progbits
