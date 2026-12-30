/**
 * @file
 * @brief Optional native module proof from an independently linked RAM-disk file.
 */
#ifndef CNOR_QEMU_MODULE_RAM_H
#define CNOR_QEMU_MODULE_RAM_H

#include "cnor/boot/info.h"
#include "cnor/memory/virtual.h"
#include "cnor/types/boolean.h"

/**
 * @brief Run the common module proof over an immutable embedded module file.
 * @param[in] boot Valid boot contract.
 * @param[in,out] space Active exclusive identity space, null for flat mode.
 * @return true after actual native execution and code clearing.
 */
cnor_bool_t
cnor_qemu_module_ram_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space);

#endif /* CNOR_QEMU_MODULE_RAM_H */
