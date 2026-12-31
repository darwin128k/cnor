/**
 * @file
 * @brief Native proof of trusted module loading from the external card.
 */
#ifndef CNOR_DB2010_MODULE_PROBE_H
#define CNOR_DB2010_MODULE_PROBE_H

#include "cnor/boot/info.h"
#include "targets/qemu/arm/memory/layout.h"
#include "cnor/types/boolean.h"

/**
 * @brief Load, execute and unload an independent native module from FAT32.
 * @param[in] boot Valid boot information retained through shutdown.
 * @param[in] layout Prepared board memory layout.
 * @return true after exact lifecycle, lease and protection checks.
 */
cnor_bool_t
cnor_db2010_module_probe(const cnor_boot_info_t *boot, const cnor_qemu_arm_memory_t *layout);

#endif /* CNOR_DB2010_MODULE_PROBE_H */
