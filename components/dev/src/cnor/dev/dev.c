/**
 * @file
 * @brief Validate and query immutable platform device descriptions.
 */
#include "cnor/dev.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_dev_validate(const cnor_dev_t *device)
{
    if (!device || !device->id || !device->compatible || !device->compatible_count ||
        device->compatible_count > LH_USIZE_T_MAX / sizeof(*device->compatible) ||
        (device->resource_count && !device->resources) ||
        device->resource_count > LH_USIZE_T_MAX / sizeof(*device->resources))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < device->compatible_count; ++i)
    {
        if (!device->compatible[i] || !device->compatible[i][0])
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (lh_str_ptr_equals(device->compatible[i], device->compatible[j], lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    for (lh_usize_t i = 0; i < device->resource_count; ++i)
    {
        const cnor_dev_resource_t *resource = &device->resources[i];
        if (!cnor_dev_resource_validate(resource))
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (resource->kind == device->resources[j].kind &&
                lh_str_ptr_equals(resource->name, device->resources[j].name, lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    return lh_bool_true;
}

lh_usize_t
cnor_dev_compatible_rank(const cnor_dev_t *device, const char *compatible)
{
    if (!device || !device->compatible || !compatible || !*compatible ||
        device->compatible_count > LH_USIZE_T_MAX / sizeof(*device->compatible))
    {
        return LH_USIZE_T_MAX;
    }
    for (lh_usize_t i = 0; i < device->compatible_count; ++i)
    {
        if (device->compatible[i] &&
            lh_str_ptr_equals(device->compatible[i], compatible, lh_bool_false))
        {
            return i;
        }
    }
    return LH_USIZE_T_MAX;
}

const cnor_dev_resource_t *
cnor_dev_find_resource(const cnor_dev_t *device, cnor_dev_resource_kind_t kind, const char *name)
{
    if (!device || !device->resources || !name || !*name ||
        device->resource_count > LH_USIZE_T_MAX / sizeof(*device->resources))
    {
        return lh_null;
    }
    for (lh_usize_t i = 0; i < device->resource_count; ++i)
    {
        const cnor_dev_resource_t *resource = &device->resources[i];
        if (resource->kind == kind && resource->name &&
            lh_str_ptr_equals(resource->name, name, lh_bool_false))
        {
            return resource;
        }
    }
    return lh_null;
}
