/**
 * @file
 * @brief Structural resource validation without platform access.
 */
#include "cnor/device/resource.h"

bool
cnor_resource_validate(const cnor_resource_t *resource)
{
    if (!resource || !resource->name || !resource->name[0])
    {
        return false;
    }
    switch (resource->kind)
    {
    case CNOR_RESOURCE_MMIO:
    case CNOR_RESOURCE_IOPORT:
        return resource->value.range.size &&
               resource->value.range.size - 1u <= UINT64_MAX - resource->value.range.base;
    case CNOR_RESOURCE_IRQ:
        return resource->value.irq.controller != 0;
    case CNOR_RESOURCE_CLOCK:
        return resource->value.clock_hz != 0;
    default:
        return false;
    }
}
