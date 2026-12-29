#ifndef CNOR_MODULE_SESSION_H
#define CNOR_MODULE_SESSION_H

#include "cnor/module/descriptor.h"

/* Caller provides storage; the core never allocates.
 * Descriptors and their contexts must outlive the session. */
struct cnor_module_session {
    const cnor_module_t **started;
    size_t capacity;
    size_t count;
};
typedef struct cnor_module_session cnor_module_session_t;

#endif
