/**
 * @file
 * @brief Implementation of the portable kernel entry.
 *
 * Delegates activation to the independent lifecycle mechanism.
 */

#include "cnor/kernel.h"
#include "cnor/types/size.h"

cnor_status_t
cnor_kernel_enter(const cnor_boot_info_t *boot, cnor_module_session_t *session,
                  const cnor_module_t *const *modules, cnor_size_t count)
{
    return cnor_modules_start(session, modules, count, boot);
}
