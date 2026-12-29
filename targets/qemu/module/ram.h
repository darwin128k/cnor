/**
 * @file
 * @brief Optional native module proof from an independently linked RAM-disk file.
 */
#ifndef CNOR_QEMU_MODULE_RAM_H
#define CNOR_QEMU_MODULE_RAM_H
#include "cnor/boot/info.h"
#include <stdbool.h>

/**
 * @brief Run the common module proof over an immutable embedded module file.
 * @param[in] boot Valid boot contract.
 * @return true after actual native execution and code clearing.
 */
bool
cnor_qemu_module_ram_probe(const cnor_boot_info_t *boot);
#endif
