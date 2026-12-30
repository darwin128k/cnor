/**
 * @file
 * @brief Named hardware resource, with explicit kind and payload.
 */
#ifndef CNOR_DEVICE_RESOURCE_H
#define CNOR_DEVICE_RESOURCE_H

#include "cnor/device/resource/kind.h"
#include "cnor/device/resource/value.h"
#include "cnor/types/boolean.h"

/**
 * @brief One named resource with borrowed immutable name.
 */
struct cnor_resource
{
    /**
     * @brief Nonempty terminated name, unique within this kind on a device.
     */
    const char *name;
    /**
     * @brief Payload selector.
     */
    cnor_resource_kind_t kind;
    /**
     * @brief Resource data in its platform domain.
     */
    cnor_resource_value_t value;
};
/**
 * @brief Alias for a named resource.
 */
typedef struct cnor_resource cnor_resource_t;

/**
 * @brief Validate the name, kind and resource extent or identity.
 * @param[in] resource Readable resource; null is invalid.
 * @return true for a recognized, representable resource.
 * This does not grant access or prove that hardware exists.
 */
cnor_bool_t
cnor_resource_validate(const cnor_resource_t *resource);

#endif /* CNOR_DEVICE_RESOURCE_H */
