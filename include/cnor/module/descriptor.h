#ifndef CNOR_MODULE_DESCRIPTOR_H
#define CNOR_MODULE_DESCRIPTOR_H

#include "cnor/module/start/callback.h"
#include "cnor/module/stop/callback.h"

#define CNOR_MODULE_VERSION 1u

/* Zero is reserved as the invalid module identifier.
 * A missing optional module does not prevent boot; required ones do. */
struct cnor_module {
    uint32_t version;
    uint32_t id;
    const uint32_t *requires;
    size_t requires_count;
    cnor_module_start_fn_t start;
    cnor_module_stop_fn_t stop;
    void *context;
};
typedef struct cnor_module cnor_module_t;

#endif
