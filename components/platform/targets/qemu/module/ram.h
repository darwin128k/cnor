/**
 * @file
 * @brief Optional native module proof from an independently linked RAM-disk file.
 */
#ifndef CNOR_QEMU_MODULE_RAM_H
#define CNOR_QEMU_MODULE_RAM_H

#include "cnor/boot/info.h"
#include "cnor/memory/virtual.h"
#include "lh/core/bool.h"
#include "targets/qemu/module/hardware.h"

/**
 * @brief Run the common module proof over an immutable embedded module file.
 * @param[in] boot Valid boot contract.
 * @param[in,out] space Active exclusive identity space, null for flat mode.
 * @param[in] hardware Exclusive native timer route.
 * @return true after actual native execution and code clearing.
 */
lh_bool_t
cnor_qemu_module_ram_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space,
                           const cnor_qemu_module_hardware_t *hardware);

#endif /* CNOR_QEMU_MODULE_RAM_H */
