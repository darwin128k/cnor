/**
 * @file
 * @brief Minimum stack requirements for the native cooperative task bootstrap.
 */
#ifndef CNOR_X86_TASK_LAYOUT_H
#define CNOR_X86_TASK_LAYOUT_H

/**
 * @brief Required stack-top alignment for the i386 GCC C calling convention.
 */
#ifndef CNOR_X86_TASK_ALIGNMENT
#    define CNOR_X86_TASK_ALIGNMENT 16u

#endif /* CNOR_X86_TASK_ALIGNMENT */

/**
 * @brief Minimum caller-provided stack extent in bytes for initialization.
 *
 * This is only a bootstrap bound, not a guarantee of application stack depth.
 */
#ifndef CNOR_X86_TASK_STACK_MIN
#    define CNOR_X86_TASK_STACK_MIN 256u

#endif /* CNOR_X86_TASK_STACK_MIN */

#endif /* CNOR_X86_TASK_LAYOUT_H */
