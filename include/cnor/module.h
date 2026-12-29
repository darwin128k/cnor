#ifndef CNOR_MODULE_H
#define CNOR_MODULE_H

#include "cnor/module/session.h"

cnor_status_t cnor_modules_start(cnor_module_session_t *session,
                                const cnor_module_t *const *modules,
                                size_t count, const cnor_boot_info_t *boot);

void cnor_modules_stop(cnor_module_session_t *session);

#endif
