/**
 * @file
 * @brief Trusted mapping from a device compatibility string to an authenticated driver.
 */
#ifndef CNOR_DEVICE_CATALOG_ENTRY_H
#define CNOR_DEVICE_CATALOG_ENTRY_H

#include "cnor/module/runtime/bindings.h"
#include "cnor/module/image/backend.h"
#include "cnor/types/numeric.h"

/**
 * @brief Exact native capability exported by a runtime device driver.
 */
#ifndef CNOR_DEVICE_DRIVER_CONTRACT
#    define CNOR_DEVICE_DRIVER_CONTRACT "cnor.device.driver"

#endif /* CNOR_DEVICE_DRIVER_CONTRACT */
/**
 * @brief ABI version of the cnor_driver_t capability.
 */
#ifndef CNOR_DEVICE_DRIVER_VERSION
#    define CNOR_DEVICE_DRIVER_VERSION 1u

#endif /* CNOR_DEVICE_DRIVER_VERSION */

/**
 * @brief Trusted immutable selection rule, never constructed from untrusted image metadata.
 */
struct cnor_device_catalog_entry
{
    /**
     * @brief Exact terminated compatible string.
     */
    const char *compatible;
    /**
     * @brief Opaque source locator understood only by the source adapter.
     */
    const char *locator;
    /**
     * @brief Required nonzero authenticated module identity.
     */
    cnor_uint32_t module_id;
    /**
     * @brief Required nonzero signature algorithm.
     */
    cnor_uint32_t algorithm;
    /**
     * @brief Required nonzero provisioned signing key identity.
     */
    cnor_uint32_t key;
    /**
     * @brief Trusted exclusive native code backend, live through detach.
     */
    const cnor_module_image_backend_t *backend;
    /**
     * @brief Trusted per-module lifecycle context, live through detach.
     */
    void *module_context;
    /**
     * @brief Trusted exact ABI binding plan, live through detach.
     */
    const cnor_module_bindings_t *bindings;
};
/**
 * @brief Alias for a trusted catalog entry.
 */
typedef struct cnor_device_catalog_entry cnor_device_catalog_entry_t;

#endif /* CNOR_DEVICE_CATALOG_ENTRY_H */
