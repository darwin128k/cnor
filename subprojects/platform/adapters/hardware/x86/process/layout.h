/**
 * @file
 * @brief Saved x86 user general-register slots for the scalar call ABI.
 */
#ifndef CNOR_X86_PROCESS_LAYOUT_H
#define CNOR_X86_PROCESS_LAYOUT_H

/**
 * @brief Operation number and result status register slot.
 */
#ifndef CNOR_X86_CALL_NUMBER
#    define CNOR_X86_CALL_NUMBER 7u

#endif /* CNOR_X86_CALL_NUMBER */
/**
 * @brief First argument and result value register slot.
 */
#ifndef CNOR_X86_CALL_FIRST
#    define CNOR_X86_CALL_FIRST 4u

#endif /* CNOR_X86_CALL_FIRST */
/**
 * @brief Second argument register slot.
 */
#ifndef CNOR_X86_CALL_SECOND
#    define CNOR_X86_CALL_SECOND 6u

#endif /* CNOR_X86_CALL_SECOND */
/**
 * @brief DPL-three software interrupt vector for scalar system calls.
 */
#ifndef CNOR_X86_SYSCALL_VECTOR
#    define CNOR_X86_SYSCALL_VECTOR 0x80u

#endif /* CNOR_X86_SYSCALL_VECTOR */

#endif /* CNOR_X86_PROCESS_LAYOUT_H */
