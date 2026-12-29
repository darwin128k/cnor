#ifndef CNOR_MODULE_H
#define CNOR_MODULE_H

#include <stddef.h>
#include <stdint.h>

#include "cnor/boot.h"

#define CNOR_MODULE_VERSION 1u

enum cnor_status {
    CNOR_OK = 0,
    CNOR_INVALID = -1,
    CNOR_DUPLICATE = -2,
    CNOR_DEPENDENCY = -3,
    CNOR_START_FAILED = -4,
    CNOR_CAPACITY = -5
};

struct cnor_module;

typedef int (*cnor_module_start_fn)(void *context,
                                    const struct cnor_boot_info *boot);
typedef void (*cnor_module_stop_fn)(void *context);

/* Zero is reserved as the invalid module identifier.
 * A missing optional module does not prevent boot; required ones do. */
struct cnor_module {
    uint32_t version;
    uint32_t id;
    const uint32_t *requires;
    size_t requires_count;
    cnor_module_start_fn start;
    cnor_module_stop_fn stop;
    void *context;
};

/* Caller provides storage; the core never allocates.
 * Descriptors and their contexts must outlive the session. */
struct cnor_module_session {
    const struct cnor_module **started;
    size_t capacity;
    size_t count;
};

int cnor_modules_start(struct cnor_module_session *session,
                       const struct cnor_module *const *modules,
                       size_t count, const struct cnor_boot_info *boot);
void cnor_modules_stop(struct cnor_module_session *session);

#endif
