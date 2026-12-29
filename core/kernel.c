#include "cnor/kernel.h"

int cnor_kernel_enter(const struct cnor_boot_info *boot,
                      struct cnor_module_session *session,
                      const struct cnor_module *const *modules, size_t count)
{
    return cnor_modules_start(session, modules, count, boot);
}
