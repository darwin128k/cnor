#ifndef CNOR_MODULE_START_CALLBACK_H
#define CNOR_MODULE_START_CALLBACK_H

#include "cnor/boot/info.h"
#include "cnor/module/status.h"

typedef cnor_status_t (*cnor_module_start_fn_t)(void *context,
                                                const cnor_boot_info_t *boot);

#endif
