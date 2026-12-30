/**
 * @file
 * @brief Native x86 exception vectors and page-fault error bits.
 */
#ifndef CNOR_X86_EXCEPTION_LAYOUT_H
#define CNOR_X86_EXCEPTION_LAYOUT_H

/**
 * @brief Native breakpoint vector.
 */
#ifndef CNOR_X86_BREAKPOINT_VECTOR
#    define CNOR_X86_BREAKPOINT_VECTOR 3u
#endif

/**
 * @brief Native page-fault vector.
 */
#ifndef CNOR_X86_PAGE_FAULT_VECTOR
#    define CNOR_X86_PAGE_FAULT_VECTOR 14u
#endif

/**
 * @brief Fault caused by protection rather than absence.
 */
#ifndef CNOR_X86_FAULT_PRESENT
#    define CNOR_X86_FAULT_PRESENT 1u
#endif

/**
 * @brief Fault caused by a write access.
 */
#ifndef CNOR_X86_FAULT_WRITE
#    define CNOR_X86_FAULT_WRITE (1u << 1)
#endif

/**
 * @brief Fault originated in user mode.
 */
#ifndef CNOR_X86_FAULT_USER
#    define CNOR_X86_FAULT_USER (1u << 2)
#endif

/**
 * @brief Fault caused by a reserved-bit violation.
 */
#ifndef CNOR_X86_FAULT_RESERVED
#    define CNOR_X86_FAULT_RESERVED (1u << 3)
#endif

/**
 * @brief Fault caused by an instruction fetch, where supported.
 */
#ifndef CNOR_X86_FAULT_EXECUTE
#    define CNOR_X86_FAULT_EXECUTE (1u << 4)
#endif

/**
 * @brief Mask for the privilege bits of the saved code selector.
 */
#ifndef CNOR_X86_SELECTOR_PRIVILEGE
#    define CNOR_X86_SELECTOR_PRIVILEGE 3u
#endif
#endif
