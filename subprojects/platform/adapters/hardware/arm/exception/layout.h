/**
 * @file
 * @brief ARM926 data fault status classifications.
 */
#ifndef CNOR_ARM_EXCEPTION_LAYOUT_H
#define CNOR_ARM_EXCEPTION_LAYOUT_H

/**
 * @brief Low four fault status bits in the CP15 data fault status register.
 */
#ifndef CNOR_ARM_FAULT_STATUS_MASK
#    define CNOR_ARM_FAULT_STATUS_MASK 0xFu

#endif /* CNOR_ARM_FAULT_STATUS_MASK */
/**
 * @brief Missing first-level translation.
 */
#ifndef CNOR_ARM_FAULT_SECTION_TRANSLATION
#    define CNOR_ARM_FAULT_SECTION_TRANSLATION 0x5u

#endif /* CNOR_ARM_FAULT_SECTION_TRANSLATION */
/**
 * @brief Missing second-level translation.
 */
#ifndef CNOR_ARM_FAULT_PAGE_TRANSLATION
#    define CNOR_ARM_FAULT_PAGE_TRANSLATION 0x7u

#endif /* CNOR_ARM_FAULT_PAGE_TRANSLATION */
/**
 * @brief Section access permission failure.
 */
#ifndef CNOR_ARM_FAULT_SECTION_PERMISSION
#    define CNOR_ARM_FAULT_SECTION_PERMISSION 0xDu

#endif /* CNOR_ARM_FAULT_SECTION_PERMISSION */
/**
 * @brief Page access permission failure.
 */
#ifndef CNOR_ARM_FAULT_PAGE_PERMISSION
#    define CNOR_ARM_FAULT_PAGE_PERMISSION 0xFu

#endif /* CNOR_ARM_FAULT_PAGE_PERMISSION */
/**
 * @brief Required instruction alignment in the supervisor ARM state.
 */
#ifndef CNOR_ARM_EXCEPTION_PC_ALIGNMENT
#    define CNOR_ARM_EXCEPTION_PC_ALIGNMENT 4u

#endif /* CNOR_ARM_EXCEPTION_PC_ALIGNMENT */

#endif /* CNOR_ARM_EXCEPTION_LAYOUT_H */
