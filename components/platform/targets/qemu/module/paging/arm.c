/**
 * @file
 * @brief Compose only the necessary supervisor mappings for ARM module staging.
 */
#include "targets/qemu/module/paging/arm.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_qemu_module_arm_space(cnor_arm_paging_t *native, cnor_virtual_backend_t *backend,
                           cnor_virtual_t *space, const cnor_qemu_arm_memory_t *layout,
                           const lh_uint32_t *extra, lh_size_t count)
{
    if (!layout || (count && !extra) ||
        !cnor_arm_paging_init(native, backend, layout->first.directory, layout->first.tables,
                              layout->first.count) ||
        !cnor_virtual_init(space, CNOR_ARM_PAGE_SIZE, backend) ||
        !cnor_qemu_arm_map_kernel(space, layout))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < count; ++i)
    {
        if (!cnor_virtual_map(space, extra[i], extra[i], LH_TRUE))
        {
            return LH_FALSE;
        }
    }
    return cnor_arm_paging_activate(native);
}
