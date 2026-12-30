/**
 * @file
 * @brief Compose only the necessary supervisor mappings for ARM module staging.
 */
#include "targets/qemu/module/paging/arm.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_qemu_module_arm_space(cnor_arm_paging_t *native, cnor_virtual_backend_t *backend,
                           cnor_virtual_t *space, const cnor_qemu_arm_memory_t *layout,
                           const cnor_uint32_t *extra, cnor_size_t count)
{
    if (!layout || (count && !extra) ||
        !cnor_arm_paging_init(native, backend, layout->first.directory, layout->first.tables,
                              layout->first.count) ||
        !cnor_virtual_init(space, CNOR_ARM_PAGE_SIZE, backend) ||
        !cnor_qemu_arm_map_kernel(space, layout))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        if (!cnor_virtual_map(space, extra[i], extra[i], CNOR_TRUE))
        {
            return CNOR_FALSE;
        }
    }
    return cnor_arm_paging_activate(native);
}
