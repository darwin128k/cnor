/**
 * @file
 * @brief Caller-owned x86 native user register continuation.
 */
#ifndef CNOR_X86_PROCESS_CONTEXT_H
#define CNOR_X86_PROCESS_CONTEXT_H

#include "lh/numeric/fixed/types.h"
/**
 * @brief Number of words in the pushad and iret frame.
 */
#ifndef CNOR_X86_PROCESS_WORDS
#    define CNOR_X86_PROCESS_WORDS 13u

#endif /* CNOR_X86_PROCESS_WORDS */
/**
 * @brief Saved instruction pointer slot.
 */
#ifndef CNOR_X86_PROCESS_PC
#    define CNOR_X86_PROCESS_PC 8u

#endif /* CNOR_X86_PROCESS_PC */
/**
 * @brief User code selector slot.
 */
#ifndef CNOR_X86_PROCESS_CS
#    define CNOR_X86_PROCESS_CS 9u

#endif /* CNOR_X86_PROCESS_CS */
/**
 * @brief Saved flags slot.
 */
#ifndef CNOR_X86_PROCESS_FLAGS
#    define CNOR_X86_PROCESS_FLAGS 10u

#endif /* CNOR_X86_PROCESS_FLAGS */
/**
 * @brief User stack pointer slot.
 */
#ifndef CNOR_X86_PROCESS_SP
#    define CNOR_X86_PROCESS_SP 11u

#endif /* CNOR_X86_PROCESS_SP */
/**
 * @brief User stack selector slot.
 */
#ifndef CNOR_X86_PROCESS_SS
#    define CNOR_X86_PROCESS_SS 12u

#endif /* CNOR_X86_PROCESS_SS */
/**
 * @brief Flat ring-three code selector.
 */
#ifndef CNOR_X86_PROCESS_USER_CS
#    define CNOR_X86_PROCESS_USER_CS 0x1bu

#endif /* CNOR_X86_PROCESS_USER_CS */
/**
 * @brief Flat ring-three data selector.
 */
#ifndef CNOR_X86_PROCESS_USER_SS
#    define CNOR_X86_PROCESS_USER_SS 0x23u

#endif /* CNOR_X86_PROCESS_USER_SS */
/**
 * @brief Initial flags with IRQs masked and no I/O privilege.
 */
#ifndef CNOR_X86_PROCESS_USER_FLAGS
#    define CNOR_X86_PROCESS_USER_FLAGS 0x2u

#endif /* CNOR_X86_PROCESS_USER_FLAGS */
/**
 * @brief Initial user status with normal IRQ delivery enabled.
 */
#ifndef CNOR_X86_PROCESS_IRQ_FLAGS
#    define CNOR_X86_PROCESS_IRQ_FLAGS 0x202u

#endif /* CNOR_X86_PROCESS_IRQ_FLAGS */
/**
 * @brief Native register frame, owned exclusively by one prepared user image.
 */
struct cnor_x86_process_context
{
    /**
     * @brief Saved native register slots, accessible only to the backend.
     */
    lh_uint32_t words[CNOR_X86_PROCESS_WORDS];
};
/**
 * @brief Alias for native register storage.
 */
typedef struct cnor_x86_process_context cnor_x86_process_context_t;

#endif /* CNOR_X86_PROCESS_CONTEXT_H */
