/**
 * @file
 * @brief Portable kernel entry contract.
 *
 * The adapter invokes this entry after preparing processor state.
 */

#ifndef CNOR_KERNEL_H
#define CNOR_KERNEL_H

#include "cnor/module.h"
#include "cnor/types/size.h"

/**
 * @brief Activate the supplied kernel modules and return to the adapter.
 * @param[in] boot Borrowed handoff valid through shutdown.
 * @param[in,out] session Initialized empty session with caller-owned storage.
 * @param[in] modules Borrowed array, NULL permitted when count is zero.
 * @param[in] count Number of selected descriptors.
 * @return Module lifecycle status; CNOR_OK means initialization completed.
 * @see cnor_modules_start
 * @note Not yet a hardware entry point, scheduler or persistent kernel loop.
 */
cnor_status_t
cnor_kernel_enter(const cnor_boot_info_t *boot, cnor_module_session_t *session,
                  const cnor_module_t *const *modules, cnor_size_t count);

#endif /* CNOR_KERNEL_H */
