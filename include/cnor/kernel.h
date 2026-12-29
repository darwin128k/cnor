#ifndef CNOR_KERNEL_H
#define CNOR_KERNEL_H
#include "cnor/module.h"

/* Enter the portable kernel after a boot adapter has prepared the handoff.
 * Returns to the caller on initialization completion or failure.
 * This is not a hardware entry point or a scheduler yet. */
int cnor_kernel_enter(const struct cnor_boot_info *boot,
                      struct cnor_module_session *session,
                      const struct cnor_module *const *modules, size_t count);
#endif
