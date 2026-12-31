/**
 * @file
 * @brief Stable per-device catalog activation state.
 */
#ifndef CNOR_DEVICE_CATALOG_STATE_H
#define CNOR_DEVICE_CATALOG_STATE_H

#include "cnor/device/binding/state.h"
#include "cnor/module/image.h"
#include "cnor/module/resolver/state.h"
#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned instance, not copyable or movable while owned.
 * All fields belong to the catalog mechanism.
 */
struct cnor_device_catalog_binding
{
    /**
     * @brief Stable identity while loading, bound or awaiting cleanup.
     */
    struct cnor_device_catalog_binding *self;
    /**
     * @brief True while a lifecycle operation executes.
     */
    cnor_bool_t busy;
    /**
     * @brief Native code and runtime ownership.
     */
    cnor_module_image_t image;
    /**
     * @brief Owned optional dependency transaction, null for a single image.
     */
    cnor_module_resolver_t *resolver;
    /**
     * @brief Driver capability lease pins the module throughout binding.
     */
    cnor_service_lease_t lease;
    /**
     * @brief Ordinary device binding using the acquired driver descriptor.
     */
    cnor_device_binding_t binding;
};
/**
 * @brief Alias for one catalog activation instance.
 */
typedef struct cnor_device_catalog_binding cnor_device_catalog_binding_t;

#endif /* CNOR_DEVICE_CATALOG_STATE_H */
