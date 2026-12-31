/**
 * @file
 * @brief Tagged resource payload alternatives.
 */
#ifndef CNOR_DEV_RESOURCE_VALUE_H
#define CNOR_DEV_RESOURCE_VALUE_H

#include "cnor/dev/resource/range.h"
#include "cnor/dev/resource/irq.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Interpret only the member selected by the resource kind.
 */
union cnor_dev_resource_value
{
    /**
     * @brief Address and byte extent for MMIO or port I/O.
     */
    cnor_dev_resource_range_t range;
    /**
     * @brief Controller and native interrupt line for IRQ.
     */
    cnor_dev_resource_irq_t irq;
    /**
     * @brief Nonzero frequency in hertz for a fixed clock.
     */
    lh_u64_t clock_hz;
};
/**
 * @brief Alias for resource payload.
 */
typedef union cnor_dev_resource_value cnor_dev_resource_value_t;

#endif /* CNOR_DEV_RESOURCE_VALUE_H */
