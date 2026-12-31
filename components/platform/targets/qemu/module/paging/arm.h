/**
 * @file
 * @brief Compose an exclusive supervisor address space for the ARM module probe.
 */
#ifndef CNOR_QEMU_MODULE_PAGING_ARM_H
#define CNOR_QEMU_MODULE_PAGING_ARM_H

#include "targets/qemu/arm/memory/layout.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Prepare and activate the isolated identity mapping for a native module.
 * No writable alias of the reserved code region is created.
 * @param[out] native Native paging state.
 * @param[out] backend Portable mapping backend.
 * @param[out] space Portable virtual space.
 * @param[in] layout Board kernel and root storage binding.
 * @param[in] extra Additional aligned identity MMIO pages, null if empty.
 * @param[in] count Number of extra pages.
 * @return true only after successful native activation.
 */
cnor_bool_t
cnor_qemu_module_arm_space(cnor_arm_paging_t *native, cnor_virtual_backend_t *backend,
                           cnor_virtual_t *space, const cnor_qemu_arm_memory_t *layout,
                           const cnor_uint32_t *extra, cnor_size_t count);

#endif /* CNOR_QEMU_MODULE_PAGING_ARM_H */
