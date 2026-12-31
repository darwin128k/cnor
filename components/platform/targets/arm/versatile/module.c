/**
 * @file
 * @brief Compose the Versatile/PB protected native module proof.
 */
#include "targets/arm/versatile/module.h"
#include "targets/qemu/module/paging/arm.h"
#include "targets/qemu/module/ram.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

lh_bool_t
cnor_versatile_module_probe(const cnor_boot_info_t *boot, const cnor_qemu_arm_memory_t *layout)
{
    cnor_arm_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    if (!cnor_qemu_module_arm_space(&native, &backend, &space, layout, LH_NULL, 0))
    {
        return LH_FALSE;
    }
    lh_bool_t ok = cnor_qemu_module_ram_probe(boot, &space);
    cnor_arm_paging_deactivate(&native);
    return ok;
}
