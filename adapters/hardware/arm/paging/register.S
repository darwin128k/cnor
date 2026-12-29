/* ARM926 MMU control, domain zero client, uncached/unbuffered mappings. */
.syntax unified
.arm
.set sctlr_m, 0x1
.set sctlr_c, 0x4
.set sctlr_i, 0x1000
.set sctlr_s, 0x100
.set sctlr_r, 0x200
.set domain_client, 1
.section .text,"ax",%progbits
.global cnor_arm_paging_enable_register
.type cnor_arm_paging_enable_register,%function
cnor_arm_paging_enable_register:
    mrc p15, 0, r1, c1, c0, 0
    tst r1, #(sctlr_m | sctlr_c)
    tsteq r1, #sctlr_i
    movne r0, #0
    bxne lr
    mov r2, #0
    mcr p15, 0, r2, c7, c10, 4
    mcr p15, 0, r2, c8, c7, 0
    mcr p15, 0, r2, c13, c0, 0
    mcr p15, 0, r0, c2, c0, 0
    mov r2, #domain_client
    mcr p15, 0, r2, c3, c0, 0
    bic r1, r1, #sctlr_r
    orr r1, r1, #sctlr_s
    orr r1, r1, #sctlr_m
    mcr p15, 0, r1, c1, c0, 0
    mov r2, #0
    mcr p15, 0, r2, c7, c5, 4
    mov r0, #1
    bx lr
.size cnor_arm_paging_enable_register, .-cnor_arm_paging_enable_register

.global cnor_arm_paging_disable_register
.type cnor_arm_paging_disable_register,%function
cnor_arm_paging_disable_register:
    mrc p15, 0, r1, c1, c0, 0
    bic r1, r1, #sctlr_m
    mcr p15, 0, r1, c1, c0, 0
    mov r0, #0
    mcr p15, 0, r0, c7, c5, 4
    mcr p15, 0, r0, c8, c7, 0
    bx lr
.size cnor_arm_paging_disable_register, .-cnor_arm_paging_disable_register

.global cnor_arm_paging_invalidate
.type cnor_arm_paging_invalidate,%function
cnor_arm_paging_invalidate:
    mov r1, #0
    mcr p15, 0, r1, c7, c10, 4
    /* Both instruction and data TLBs; full invalidation also covers a new L1 entry. */
    mcr p15, 0, r1, c8, c7, 0
    mcr p15, 0, r1, c7, c5, 4
    bx lr
.size cnor_arm_paging_invalidate, .-cnor_arm_paging_invalidate
.global cnor_arm_paging_switch_register
.type cnor_arm_paging_switch_register,%function
cnor_arm_paging_switch_register:
    mov r1, #0
    mcr p15, 0, r1, c7, c10, 4
    mcr p15, 0, r0, c2, c0, 0
    mcr p15, 0, r1, c8, c7, 0
    mcr p15, 0, r1, c7, c5, 4
    bx lr
.size cnor_arm_paging_switch_register, .-cnor_arm_paging_switch_register
.section .note.GNU-stack,"",%progbits
