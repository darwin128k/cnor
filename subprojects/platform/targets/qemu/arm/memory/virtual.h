/**
 * @file
 * @brief Shared ARM926 native MMU composition.
 */
#ifndef CNOR_QEMU_ARM_MEMORY_VIRTUAL_H
#define CNOR_QEMU_ARM_MEMORY_VIRTUAL_H

#include "cnor/memory/physical.h"
#include "targets/qemu/arm/memory/layout.h"
#include "cnor/types/boolean.h"

/**
 * @brief Verify real ARM926 page mappings and shared alias and fault probes.
 * @param[in,out] physical Initialized allocator, exclusively accessed.
 * @param[in] layout Board memory binding and native root storage.
 * @return true after translation, fault retry and physical frame release.
 *
 * Requires masked interrupts and the MMU and both caches disabled.
 */
cnor_bool_t
cnor_qemu_arm_virtual_test(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout);

#endif /* CNOR_QEMU_ARM_MEMORY_VIRTUAL_H */
