/**
 * @file
 * @brief Validate and query immutable platform device descriptions.
 */
#include "cnor/device.h"
#include "lh/text.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

lh_bool_t
cnor_device_validate(const cnor_device_t *device)
{
    if (!device || !device->id || !device->compatible || !device->compatible_count ||
        device->compatible_count > LH_SIZE_MAX / sizeof(*device->compatible) ||
        (device->resource_count && !device->resources) ||
        device->resource_count > LH_SIZE_MAX / sizeof(*device->resources))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < device->compatible_count; ++i)
    {
        if (!device->compatible[i] || !device->compatible[i][0])
        {
            return LH_FALSE;
        }
        for (lh_size_t j = 0; j < i; ++j)
        {
            if (lh_text_equal(device->compatible[i], device->compatible[j]))
            {
                return LH_FALSE;
            }
        }
    }
    for (lh_size_t i = 0; i < device->resource_count; ++i)
    {
        const cnor_resource_t *resource = &device->resources[i];
        if (!cnor_resource_validate(resource))
        {
            return LH_FALSE;
        }
        for (lh_size_t j = 0; j < i; ++j)
        {
            if (resource->kind == device->resources[j].kind &&
                lh_text_equal(resource->name, device->resources[j].name))
            {
                return LH_FALSE;
            }
        }
    }
    return LH_TRUE;
}

lh_size_t
cnor_device_compatible_rank(const cnor_device_t *device, const char *compatible)
{
    if (!device || !device->compatible || !compatible || !*compatible ||
        device->compatible_count > LH_SIZE_MAX / sizeof(*device->compatible))
    {
        return LH_SIZE_MAX;
    }
    for (lh_size_t i = 0; i < device->compatible_count; ++i)
    {
        if (lh_text_equal(device->compatible[i], compatible))
        {
            return i;
        }
    }
    return LH_SIZE_MAX;
}

const cnor_resource_t *
cnor_device_resource(const cnor_device_t *device, cnor_resource_kind_t kind, const char *name)
{
    if (!device || !device->resources || !name || !*name ||
        device->resource_count > LH_SIZE_MAX / sizeof(*device->resources))
    {
        return LH_NULL;
    }
    for (lh_size_t i = 0; i < device->resource_count; ++i)
    {
        const cnor_resource_t *resource = &device->resources[i];
        if (resource->kind == kind && lh_text_equal(resource->name, name))
        {
            return resource;
        }
    }
    return LH_NULL;
}
