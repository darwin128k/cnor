/**
 * @file
 * @brief Entry callbacks used by separately linked native fixtures.
 */
#ifndef CNOR_QEMU_MODULE_ENTRY_H
#define CNOR_QEMU_MODULE_ENTRY_H

#include "cnor/module/descriptor.h"

/**
 * @brief Independently linked native start callback.
 * @param[in,out] context Trusted fixture context.
 * @param[in] boot Valid boot information.
 * @return CNOR_OK after the expected native state change.
 */
cnor_status_t
cnor_native_module_start(void *context, const cnor_boot_info_t *boot);

/**
 * @brief Independently linked native stop callback.
 * @param[in,out] context Trusted fixture context.
 */
void
cnor_native_module_stop(void *context);

#endif /* CNOR_QEMU_MODULE_ENTRY_H */
