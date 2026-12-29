/**
 * @file
 * @brief ARM AAPCS stack preparation constraints.
 */
#ifndef CNOR_ARM_TASK_LAYOUT_H
#define CNOR_ARM_TASK_LAYOUT_H

/**
 * @brief AAPCS public-interface stack alignment in bytes.
 */
#ifndef CNOR_ARM_TASK_ALIGNMENT
#    define CNOR_ARM_TASK_ALIGNMENT 8u
#endif

/**
 * @brief Minimum bootstrap stack extent in bytes.
 */
#ifndef CNOR_ARM_TASK_STACK_MIN
#    define CNOR_ARM_TASK_STACK_MIN 256u
#endif
#endif
