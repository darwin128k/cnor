/**
 * @file
 * @brief Saved arm user general-register slots for the scalar call ABI.
 */
#ifndef CNOR_ARM_PROCESS_LAYOUT_H
#define CNOR_ARM_PROCESS_LAYOUT_H

/**
 * @brief Operation number and result status register slot.
 */
#ifndef CNOR_ARM_CALL_NUMBER
#    define CNOR_ARM_CALL_NUMBER 0u

#endif /* CNOR_ARM_CALL_NUMBER */
/**
 * @brief First argument and result value register slot.
 */
#ifndef CNOR_ARM_CALL_FIRST
#    define CNOR_ARM_CALL_FIRST 1u

#endif /* CNOR_ARM_CALL_FIRST */
/**
 * @brief Second argument register slot.
 */
#ifndef CNOR_ARM_CALL_SECOND
#    define CNOR_ARM_CALL_SECOND 2u

#endif /* CNOR_ARM_CALL_SECOND */

#endif /* CNOR_ARM_PROCESS_LAYOUT_H */
