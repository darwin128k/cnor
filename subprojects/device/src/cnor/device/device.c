/**
 * @file
 * @brief Validate and query immutable platform device descriptions.
 */
#include "cnor/device.h"
#include "cnor/text.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_device_validate(const cnor_device_t *device)
{
    if (!device || !device->id || !device->compatible || !device->compatible_count ||
        device->compatible_count > CNOR_SIZE_MAX / sizeof(*device->compatible) ||
        (device->resource_count && !device->resources) ||
        device->resource_count > CNOR_SIZE_MAX / sizeof(*device->resources))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < device->compatible_count; ++i)
    {
        if (!device->compatible[i] || !device->compatible[i][0])
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            if (cnor_text_equal(device->compatible[i], device->compatible[j]))
            {
                return CNOR_FALSE;
            }
        }
    }
    for (cnor_size_t i = 0; i < device->resource_count; ++i)
    {
        const cnor_resource_t *resource = &device->resources[i];
        if (!cnor_resource_validate(resource))
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            if (resource->kind == device->resources[j].kind &&
                cnor_text_equal(resource->name, device->resources[j].name))
            {
                return CNOR_FALSE;
            }
        }
    }
    return CNOR_TRUE;
}

cnor_size_t
cnor_device_compatible_rank(const cnor_device_t *device, const char *compatible)
{
    if (!device || !device->compatible || !compatible || !*compatible ||
        device->compatible_count > CNOR_SIZE_MAX / sizeof(*device->compatible))
    {
        return CNOR_SIZE_MAX;
    }
    for (cnor_size_t i = 0; i < device->compatible_count; ++i)
    {
        if (cnor_text_equal(device->compatible[i], compatible))
        {
            return i;
        }
    }
    return CNOR_SIZE_MAX;
}

const cnor_resource_t *
cnor_device_resource(const cnor_device_t *device, cnor_resource_kind_t kind, const char *name)
{
    if (!device || !device->resources || !name || !*name ||
        device->resource_count > CNOR_SIZE_MAX / sizeof(*device->resources))
    {
        return CNOR_NULL;
    }
    for (cnor_size_t i = 0; i < device->resource_count; ++i)
    {
        const cnor_resource_t *resource = &device->resources[i];
        if (resource->kind == kind && cnor_text_equal(resource->name, name))
        {
            return resource;
        }
    }
    return CNOR_NULL;
}
