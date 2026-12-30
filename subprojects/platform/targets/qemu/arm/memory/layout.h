/**
 * @file
 * @brief Explicit board memory binding for common ARM926 integration probes.
 */
#ifndef CNOR_QEMU_ARM_MEMORY_LAYOUT_H
#define CNOR_QEMU_ARM_MEMORY_LAYOUT_H

#include "targets/qemu/arm/memory/root.h"
#include "cnor/memory/virtual.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Prepared board-specific identity regions and native root storage.
 */
struct cnor_qemu_arm_memory
{
    /**
     * @brief Exclusive low-vector region end (from zero).
     */
    cnor_uintptr_t vector_end;
    /**
     * @brief Inclusive linked kernel image address.
     */
    cnor_uintptr_t image_start;
    /**
     * @brief Exclusive kernel image end, including root storage.
     */
    cnor_uintptr_t image_end;
    /**
     * @brief Page-aligned IRQ-controller MMIO base.
     */
    cnor_uintptr_t irq;
    /**
     * @brief Page-aligned timer MMIO base.
     */
    cnor_uintptr_t timer;
    /**
     * @brief Native first root storage.
     */
    cnor_qemu_arm_root_t first;
    /**
     * @brief Native second root storage.
     */
    cnor_qemu_arm_root_t second;
};
/**
 * @brief Alias for board-specific memory binding.
 */
typedef struct cnor_qemu_arm_memory cnor_qemu_arm_memory_t;

/**
 * @brief Map the low vectors and linked image as supervisor-only.
 * @param[in,out] space Initialized native virtual space.
 * @param[in] layout Borrowed board-specific memory binding.
 * @return true if all required identity mappings were established.
 */
cnor_bool_t
cnor_qemu_arm_map_kernel(cnor_virtual_t *space, const cnor_qemu_arm_memory_t *layout);

#endif /* CNOR_QEMU_ARM_MEMORY_LAYOUT_H */
