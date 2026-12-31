/**
 * @file
 * @brief Structural resource validation without platform access.
 */
#include "cnor/dev/resource.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_dev_resource_validate(const cnor_dev_resource_t *resource)
{
    if (!resource || !resource->name || !resource->name[0])
    {
        return lh_bool_false;
    }
    switch (resource->kind)
    {
    case CNOR_DEV_RESOURCE_MMIO:
    case CNOR_DEV_RESOURCE_IOPORT:
        return resource->value.range.size &&
               resource->value.range.size - 1u <= LH_U64_T_MAX - resource->value.range.base;
    case CNOR_DEV_RESOURCE_IRQ:
        return resource->value.irq.controller != 0;
    case CNOR_DEV_RESOURCE_CLOCK:
        return resource->value.clock_hz != 0;
    default:
        return lh_bool_false;
    }
}
