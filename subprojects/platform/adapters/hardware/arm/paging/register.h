/**
 * @file
 * @brief Privileged ARM926 paging register operations.
 */
#ifndef CNOR_ARM_PAGING_REGISTER_H
#define CNOR_ARM_PAGING_REGISTER_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Install a prepared ARM coarse page directory and enable paging.
 * @param[in] directory Identity physical address of a 16-KiB-aligned directory.
 * @return true on activation, false if MMU or either cache already enabled.
 *
 * Requires paging disabled on entry and code, stack and control structures
 * identity mapped in the new address space.
 */
cnor_bool_t
cnor_arm_paging_enable_register(cnor_uint32_t directory);

/**
 * @brief Disable paging while executing identity-mapped code and stack.
 */
void
cnor_arm_paging_disable_register(void);

/**
 * @brief Drain writes and invalidate all address translations on the current CPU.
 */
void
cnor_arm_paging_invalidate(void);
/**
 * @brief Replace the directory while paging remains enabled and flush translations.
 * @param[in] directory Physical base of the new directory.
 */
void
cnor_arm_paging_switch_register(cnor_uint32_t directory);

#endif /* CNOR_ARM_PAGING_REGISTER_H */
