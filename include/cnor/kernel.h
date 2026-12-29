#ifndef CNOR_KERNEL_H
#define CNOR_KERNEL_H

#include "cnor/module.h"

/* Enter the portable kernel after a boot adapter has prepared the handoff.
 * Returns to the caller on initialization completion or failure.
 * This is not a hardware entry point or a scheduler yet. */
cnor_status_t cnor_kernel_enter(const cnor_boot_info_t *boot,
                               cnor_module_session_t *session,
                               const cnor_module_t *const *modules, size_t count);

#endif
