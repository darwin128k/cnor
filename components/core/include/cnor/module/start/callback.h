/**
 * @file
 * @brief Module start callback type.
 *
 * A standalone lifecycle function type usable by a backend or built-in module.
 */

#ifndef CNOR_MODULE_START_CALLBACK_H
#define CNOR_MODULE_START_CALLBACK_H

#include "cnor/boot/info.h"
#include "cnor/module/status.h"

/**
 * @brief Start one module after its dependencies.
 * @param[in,out] context Borrowed module context; nullability is defined by the module.
 * @param[in] boot Valid borrowed handoff, alive through shutdown.
 * @return CNOR_OK on success; any other status on failure.
 * @note A failing callback synchronously cleans up its own partial changes,
 * including notifications and other asynchronous code references. No registered
 * callable pointer or running work may survive a failed start.
 */
typedef cnor_status_t (*cnor_module_start_fn_t)(void *context, const cnor_boot_info_t *boot);

#endif /* CNOR_MODULE_START_CALLBACK_H */
