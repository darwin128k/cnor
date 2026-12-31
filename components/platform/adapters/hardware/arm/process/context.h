/**
 * @file
 * @brief Caller-owned arm native user register continuation.
 */
#ifndef CNOR_ARM_PROCESS_CONTEXT_H
#define CNOR_ARM_PROCESS_CONTEXT_H

#include "lh/numeric/fixed/types.h"
/**
 * @brief Number of saved user context words.
 */
#ifndef CNOR_ARM_PROCESS_WORDS
#    define CNOR_ARM_PROCESS_WORDS 17u

#endif /* CNOR_ARM_PROCESS_WORDS */
/**
 * @brief Saved return instruction address slot.
 */
#ifndef CNOR_ARM_PROCESS_PC
#    define CNOR_ARM_PROCESS_PC 13u

#endif /* CNOR_ARM_PROCESS_PC */
/**
 * @brief Saved user CPSR slot.
 */
#ifndef CNOR_ARM_PROCESS_FLAGS
#    define CNOR_ARM_PROCESS_FLAGS 14u

#endif /* CNOR_ARM_PROCESS_FLAGS */
/**
 * @brief Saved user stack pointer slot.
 */
#ifndef CNOR_ARM_PROCESS_SP
#    define CNOR_ARM_PROCESS_SP 15u

#endif /* CNOR_ARM_PROCESS_SP */
/**
 * @brief Saved user link register slot.
 */
#ifndef CNOR_ARM_PROCESS_LR
#    define CNOR_ARM_PROCESS_LR 16u

#endif /* CNOR_ARM_PROCESS_LR */
/**
 * @brief Initial ARM user mode with IRQ and FIQ masked.
 */
#ifndef CNOR_ARM_PROCESS_USER_FLAGS
#    define CNOR_ARM_PROCESS_USER_FLAGS 0xd0u

#endif /* CNOR_ARM_PROCESS_USER_FLAGS */
/**
 * @brief Initial user status with normal IRQ delivery enabled.
 */
#ifndef CNOR_ARM_PROCESS_IRQ_FLAGS
#    define CNOR_ARM_PROCESS_IRQ_FLAGS 0x50u

#endif /* CNOR_ARM_PROCESS_IRQ_FLAGS */
/**
 * @brief Native register frame, owned exclusively by one prepared user image.
 */
struct cnor_arm_process_context
{
    /**
     * @brief Saved native register slots, accessible only to the backend.
     */
    lh_uint32_t words[CNOR_ARM_PROCESS_WORDS];
};
/**
 * @brief Alias for native register storage.
 */
typedef struct cnor_arm_process_context cnor_arm_process_context_t;

#endif /* CNOR_ARM_PROCESS_CONTEXT_H */
