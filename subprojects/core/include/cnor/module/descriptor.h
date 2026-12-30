/**
 * @file
 * @brief Descriptor of one independently registered module.
 *
 * Lifecycle callbacks are paired with declared dependency identifiers.
 */

#ifndef CNOR_MODULE_DESCRIPTOR_H
#define CNOR_MODULE_DESCRIPTOR_H

#include "cnor/module/start/callback.h"
#include "cnor/module/stop/callback.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Version accepted by the module contract.
 */
#ifndef CNOR_MODULE_VERSION
#    define CNOR_MODULE_VERSION 1u

#endif /* CNOR_MODULE_VERSION */

/**
 * @brief Reserved module identifier; never identifies a module.
 */
#ifndef CNOR_MODULE_ID_INVALID
#    define CNOR_MODULE_ID_INVALID 0u

#endif /* CNOR_MODULE_ID_INVALID */

/**
 * @brief Descriptor of one independently registered module.
 * Identifiers are nonzero and unique within a session.
 * An omitted module is allowed unless required by another.
 */
struct cnor_module
{
    /**
     * @brief Descriptor contract version.
     */
    cnor_uint32_t version;
    /**
     * @brief Nonzero unique module identifier.
     */
    cnor_uint32_t id;
    /**
     * @brief Borrowed required-identifier array; may be NULL when empty.
     */
    const cnor_uint32_t *
        requires;
    /**
     * @brief Number of required identifiers.
     */
    cnor_size_t requires_count;
    /**
     * @brief Required activation callback.
     */
    cnor_module_start_fn_t start;
    /**
     * @brief Optional shutdown callback; NULL means no shutdown action.
     */
    cnor_module_stop_fn_t stop;
    /**
     * @brief Borrowed module state, with lifetime covering the session.
     */
    void *context;
};
/**
 * @brief Alias for the named structure.
 */
typedef struct cnor_module cnor_module_t;

#endif /* CNOR_MODULE_DESCRIPTOR_H */
