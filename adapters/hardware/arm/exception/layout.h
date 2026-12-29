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
#endif
/**
 * @brief Missing first-level translation.
 */
#ifndef CNOR_ARM_FAULT_SECTION_TRANSLATION
#    define CNOR_ARM_FAULT_SECTION_TRANSLATION 0x5u
#endif
/**
 * @brief Missing second-level translation.
 */
#ifndef CNOR_ARM_FAULT_PAGE_TRANSLATION
#    define CNOR_ARM_FAULT_PAGE_TRANSLATION 0x7u
#endif
/**
 * @brief Section access permission failure.
 */
#ifndef CNOR_ARM_FAULT_SECTION_PERMISSION
#    define CNOR_ARM_FAULT_SECTION_PERMISSION 0xDu
#endif
/**
 * @brief Page access permission failure.
 */
#ifndef CNOR_ARM_FAULT_PAGE_PERMISSION
#    define CNOR_ARM_FAULT_PAGE_PERMISSION 0xFu
#endif
/**
 * @brief Required instruction alignment in the supervisor ARM state.
 */
#ifndef CNOR_ARM_EXCEPTION_PC_ALIGNMENT
#    define CNOR_ARM_EXCEPTION_PC_ALIGNMENT 4u
#endif
#endif
