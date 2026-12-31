/**
 * @file
 * @brief Tagged resource payload alternatives.
 */
#ifndef CNOR_DEVICE_RESOURCE_VALUE_H
#define CNOR_DEVICE_RESOURCE_VALUE_H

#include "cnor/device/resource/range.h"
#include "cnor/device/resource/irq.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Interpret only the member selected by the resource kind.
 */
union cnor_resource_value
{
    /**
     * @brief Address and byte extent for MMIO or port I/O.
     */
    cnor_resource_range_t range;
    /**
     * @brief Controller and native interrupt line for IRQ.
     */
    cnor_resource_irq_t irq;
    /**
     * @brief Nonzero frequency in hertz for a fixed clock.
     */
    lh_uint64_t clock_hz;
};
/**
 * @brief Alias for resource payload.
 */
typedef union cnor_resource_value cnor_resource_value_t;

#endif /* CNOR_DEVICE_RESOURCE_VALUE_H */
