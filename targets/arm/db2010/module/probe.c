/**
 * @file
 * @brief Select the real card source for the shared native module proof.
 */
#include "targets/arm/db2010/module/probe.h"
#include "targets/arm/db2010/storage/mount.h"
#include "targets/qemu/module/probe.h"
#include "targets/qemu/module/native.h"

bool
cnor_db2010_module_probe(const cnor_boot_info_t *boot)
{
    cnor_qemu_module_native_t native;
    cnor_module_image_backend_t backend;
    return cnor_qemu_module_backend(&backend, &native) &&
           cnor_qemu_module_probe(boot, &backend, cnor_db2010_card_visit,
                                  "/card/long program folder/runtime module.cnm") &&
           !native.occupied && cnor_qemu_module_cleared();
}
