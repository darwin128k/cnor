/**
 * @file
 * @brief Select the real card source for the shared native module proof.
 */
#include "targets/arm/db2010/module/probe.h"
#include "targets/arm/db2010/storage/mount.h"
#include "targets/qemu/module/probe.h"
#include "targets/qemu/module/native.h"
#include "targets/qemu/module/paging/arm.h"
#include "adapters/hardware/db2010/mstick/register.h"

bool
cnor_db2010_module_probe(const cnor_boot_info_t *boot, const cnor_qemu_arm_memory_t *layout)
{
    cnor_arm_paging_t paging;
    cnor_virtual_backend_t mapping;
    cnor_virtual_t space;
    uint32_t mmio[] = {CNOR_DB2010_MSTICK_BASE, CNOR_DB2010_MSTICK_GPIO_BASE};
    if (!cnor_qemu_module_arm_space(&paging, &mapping, &space, layout, mmio,
                                    sizeof(mmio) / sizeof(mmio[0])))
    {
        return false;
    }
    cnor_qemu_module_native_t native;
    cnor_module_image_backend_t backend;
    native.arena.sealed = false;
    bool ok = !cnor_qemu_module_backend(&backend, &native, &space, CNOR_MODULE_CODE_WX) &&
              cnor_qemu_module_backend(&backend, &native, &space, CNOR_MODULE_CODE_READ_ONLY);
    if (ok)
    {
        ok = cnor_qemu_module_probe(boot, &backend, cnor_db2010_card_visit,
                                    "/card/long program folder/runtime module.cnm");
        ok = cnor_qemu_module_finish(&native) && ok;
    }
    cnor_arm_paging_deactivate(&paging);
    return ok;
}
