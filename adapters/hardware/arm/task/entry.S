/* ARMv5 AAPCS integer context switch at a cooperative C call boundary. */
.syntax unified
.arm
.set frame_bytes, 36
.set frame_r4, 0
.set frame_r5, 4
.set frame_r6, 8
.set frame_r7, 12
.set frame_r8, 16
.set frame_r9, 20
.set frame_r10, 24
.set frame_r11, 28
.set frame_lr, 32

.section .text,"ax",%progbits
.global cnor_arm_context_switch
.type cnor_arm_context_switch,%function
cnor_arm_context_switch:
    stmdb sp!, {r4-r11, lr}
    str sp, [r0]
    ldr sp, [r1]
    ldmia sp!, {r4-r11, lr}
    bx lr
.size cnor_arm_context_switch, .-cnor_arm_context_switch

.global cnor_arm_task_seed
.type cnor_arm_task_seed,%function
cnor_arm_task_seed:
    sub r1, r1, #frame_bytes
    str r1, [r0]
    str r3, [r1, #frame_r4]
    str r2, [r1, #frame_r5]
    mov r0, #0
    str r0, [r1, #frame_r6]
    str r0, [r1, #frame_r7]
    str r0, [r1, #frame_r8]
    str r0, [r1, #frame_r9]
    str r0, [r1, #frame_r10]
    str r0, [r1, #frame_r11]
    ldr r0, =task_trampoline
    str r0, [r1, #frame_lr]
    bx lr
.size cnor_arm_task_seed, .-cnor_arm_task_seed

.type task_trampoline,%function
task_trampoline:
    mov r0, r4
    blx r5
1:
    b 1b
.size task_trampoline, .-task_trampoline
.ltorg
.section .note.GNU-stack,"",%progbits
