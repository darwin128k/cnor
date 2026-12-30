/**
 * @file
 * @brief Shared ARM926 independent address-space integration.
 */
#ifndef CNOR_QEMU_ARM_MEMORY_SPACE_H
#define CNOR_QEMU_ARM_MEMORY_SPACE_H

#include "cnor/memory/physical.h"
#include "targets/qemu/arm/memory/layout.h"
#include "cnor/types/boolean.h"

/**
 * @brief Test independent page-table roots, user execution and scalar IPC.
 * @param[in,out] physical Initialized physical allocator.
 * @param[in] layout Board-specific identity ranges and roots.
 * @return true after private mappings, protected user execution and message transfer pass.
 */
cnor_bool_t
cnor_qemu_arm_space_test(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout);

#endif /* CNOR_QEMU_ARM_MEMORY_SPACE_H */
