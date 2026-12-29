/**
 * @file
 * @brief Native proof of trusted module loading from the external card.
 */
#ifndef CNOR_DB2010_MODULE_PROBE_H
#define CNOR_DB2010_MODULE_PROBE_H
#include "cnor/boot/info.h"
#include <stdbool.h>

/**
 * @brief Load, execute and unload an independent native module from FAT32.
 * @param[in] boot Valid boot information retained through shutdown.
 * @return true after exact lifecycle and lease checks.
 */
bool
cnor_db2010_module_probe(const cnor_boot_info_t *boot);
#endif
