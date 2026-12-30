/**
 * @file
 * @brief Privileged x86 paging register operations.
 */
#ifndef CNOR_X86_PAGING_REGISTER_H
#define CNOR_X86_PAGING_REGISTER_H

#include "cnor/types/numeric.h"

/**
 * @brief Install a prepared legacy page directory and enable paging.
 * @param[in] directory Identity physical address of a page-aligned directory.
 *
 * Requires paging disabled on entry and code, stack and control structures
 * identity mapped in the new address space.
 */
void
cnor_x86_paging_enable_register(cnor_uint32_t directory);

/**
 * @brief Disable paging while executing identity-mapped code and stack.
 */
void
cnor_x86_paging_disable_register(void);

/**
 * @brief Invalidate a virtual page translation on the current CPU.
 * @param[in] address Virtual page base.
 */
void
cnor_x86_paging_invalidate(cnor_uint32_t address);
/**
 * @brief Replace the directory while paging remains enabled and flush translations.
 * @param[in] directory Physical base of the new directory.
 */
void
cnor_x86_paging_switch_register(cnor_uint32_t directory);

#endif /* CNOR_X86_PAGING_REGISTER_H */
