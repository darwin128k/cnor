/**
 * @file
 * @brief Select the real card source for the shared native module proof.
 */
#include "targets/arm/db2010/module/probe.h"
#include "targets/arm/db2010/storage/mount.h"
#include "targets/qemu/module/probe.h"
#include "targets/qemu/module/paging/arm.h"
#include "adapters/hardware/db2010/mstick/register.h"
#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_db2010_module_probe(const cnor_boot_info_t *boot, const cnor_qemu_arm_memory_t *layout)
{
    cnor_arm_paging_t paging;
    cnor_virtual_backend_t mapping;
    cnor_virtual_t space;
    lh_uint32_t mmio[] = {CNOR_DB2010_MSTICK_BASE, CNOR_DB2010_MSTICK_GPIO_BASE};
    if (!cnor_qemu_module_arm_space(&paging, &mapping, &space, layout, mmio,
                                    sizeof(mmio) / sizeof(mmio[0])))
    {
        return LH_FALSE;
    }
    lh_bool_t ok = cnor_qemu_module_probe(boot, &space, cnor_db2010_card_visit,
                                          "/card/long program folder/runtime module.cnm",
                                          "/card/long program folder/service provider.cnm");
    cnor_arm_paging_deactivate(&paging);
    return ok;
}
