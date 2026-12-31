/**
 * @file
 * @brief Module lifecycle operations.
 *
 * The mechanism resolves dependencies without allocation and can roll back activation.
 */

#ifndef CNOR_MODULE_H
#define CNOR_MODULE_H

#include "cnor/module/session.h"
#include "cnor/types/size.h"

/**
 * @brief Start selected modules in dependency order.
 * @param[in,out] session Initialized empty session with writable caller-owned storage.
 * @param[in] modules Borrowed array of descriptors; NULL allowed when count is zero.
 * @param[in] count Number of descriptors.
 * @param[in] boot Borrowed validated handoff.
 * @retval CNOR_OK All selected modules started.
 * @retval CNOR_INVALID Malformed inputs or nonempty session.
 * @retval CNOR_CAPACITY Not enough storage.
 * @retval CNOR_DUPLICATE Repeated identifier.
 * @retval CNOR_DEPENDENCY Missing requirement or cycle.
 * @retval CNOR_START_FAILED Callback reported failure.
 * @note Any successfully activated modules are rolled back in reverse order on failure.
 */
cnor_status_t
cnor_modules_start(cnor_module_session_t *session, const cnor_module_t *const *modules,
                   cnor_size_t count, const cnor_boot_info_t *boot);

/**
 * @brief Stop active modules in reverse activation order.
 * @param[in,out] session Initialized session to clear; NULL is a no-op.
 */
void
cnor_modules_stop(cnor_module_session_t *session);

#endif /* CNOR_MODULE_H */
