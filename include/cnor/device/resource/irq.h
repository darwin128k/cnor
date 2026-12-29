/**
 * @file
 * @brief Interrupt resource in a named controller domain.
 */
#ifndef CNOR_DEVICE_RESOURCE_IRQ_H
#define CNOR_DEVICE_RESOURCE_IRQ_H
#include <stdint.h>

/**
 * @brief Controller-relative interrupt identity.
 */
struct cnor_resource_irq
{
    /**
     * @brief Nonzero platform-assigned interrupt controller identifier.
     */
    uint32_t controller;
    /**
     * @brief Native line number within that controller, including zero.
     */
    uint32_t line;
};
/**
 * @brief Alias for an interrupt resource.
 */
typedef struct cnor_resource_irq cnor_resource_irq_t;
#endif
