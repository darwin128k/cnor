/**
 * @file
 * @brief Caller-owned x86 native user register continuation.
 */
#ifndef CNOR_X86_PROCESS_CONTEXT_H
#define CNOR_X86_PROCESS_CONTEXT_H
#include "cnor/types/numeric.h"
/**
 * @brief Number of words in the pushad and iret frame.
 */
#ifndef CNOR_X86_PROCESS_WORDS
#    define CNOR_X86_PROCESS_WORDS 13u
#endif
/**
 * @brief Saved instruction pointer slot.
 */
#ifndef CNOR_X86_PROCESS_PC
#    define CNOR_X86_PROCESS_PC 8u
#endif
/**
 * @brief User code selector slot.
 */
#ifndef CNOR_X86_PROCESS_CS
#    define CNOR_X86_PROCESS_CS 9u
#endif
/**
 * @brief Saved flags slot.
 */
#ifndef CNOR_X86_PROCESS_FLAGS
#    define CNOR_X86_PROCESS_FLAGS 10u
#endif
/**
 * @brief User stack pointer slot.
 */
#ifndef CNOR_X86_PROCESS_SP
#    define CNOR_X86_PROCESS_SP 11u
#endif
/**
 * @brief User stack selector slot.
 */
#ifndef CNOR_X86_PROCESS_SS
#    define CNOR_X86_PROCESS_SS 12u
#endif
/**
 * @brief Flat ring-three code selector.
 */
#ifndef CNOR_X86_PROCESS_USER_CS
#    define CNOR_X86_PROCESS_USER_CS 0x1bu
#endif
/**
 * @brief Flat ring-three data selector.
 */
#ifndef CNOR_X86_PROCESS_USER_SS
#    define CNOR_X86_PROCESS_USER_SS 0x23u
#endif
/**
 * @brief Initial flags with IRQs masked and no I/O privilege.
 */
#ifndef CNOR_X86_PROCESS_USER_FLAGS
#    define CNOR_X86_PROCESS_USER_FLAGS 0x2u
#endif
/**
 * @brief Initial user status with normal IRQ delivery enabled.
 */
#ifndef CNOR_X86_PROCESS_IRQ_FLAGS
#    define CNOR_X86_PROCESS_IRQ_FLAGS 0x202u
#endif
/**
 * @brief Native register frame, owned exclusively by one prepared user image.
 */
struct cnor_x86_process_context
{
    /**
     * @brief Saved native register slots, accessible only to the backend.
     */
    cnor_uint32_t words[CNOR_X86_PROCESS_WORDS];
};
/**
 * @brief Alias for native register storage.
 */
typedef struct cnor_x86_process_context cnor_x86_process_context_t;
#endif
