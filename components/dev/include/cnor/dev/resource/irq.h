/**
 * @file
 * @brief Interrupt resource in a named controller domain.
 */
#ifndef CNOR_DEV_RESOURCE_IRQ_H
#define CNOR_DEV_RESOURCE_IRQ_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Controller-relative interrupt identity.
 */
struct cnor_dev_resource_irq
{
    /**
     * @brief Nonzero platform-assigned interrupt controller identifier.
     */
    lh_uint32_t controller;
    /**
     * @brief Native line number within that controller, including zero.
     */
    lh_uint32_t line;
};
/**
 * @brief Alias for an interrupt resource.
 */
typedef struct cnor_dev_resource_irq cnor_dev_resource_irq_t;

#endif /* CNOR_DEV_RESOURCE_IRQ_H */
