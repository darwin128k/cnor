/**
 * @file
 * @brief Caller-owned module lifecycle session.
 *
 * The caller supplies storage; descriptors and contexts outlive the session.
 */

#ifndef CNOR_MODULE_SESSION_H
#define CNOR_MODULE_SESSION_H

#include "cnor/module/descriptor.h"
#include "cnor/types/size.h"

/**
 * @brief Caller-owned module lifecycle session.
 * The caller supplies storage; descriptors and contexts outlive the session.
 */
struct cnor_module_session
{
    /**
     * @brief Writable storage for activated descriptors in start order.
     */
    const cnor_module_t **started;
    /**
     * @brief Number of writable descriptor slots.
     */
    cnor_size_t capacity;
    /**
     * @brief Current number of active modules, initially zero.
     */
    cnor_size_t count;
};
/**
 * @brief Alias for the named structure.
 */
typedef struct cnor_module_session cnor_module_session_t;

#endif /* CNOR_MODULE_SESSION_H */
