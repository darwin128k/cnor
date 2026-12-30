/**
 * @file
 * @brief Transport-independent device resource kinds.
 */
#ifndef CNOR_DEVICE_RESOURCE_KIND_H
#define CNOR_DEVICE_RESOURCE_KIND_H

/**
 * @brief Resources already translated into the platform's address domains.
 */
enum cnor_resource_kind
{
    /**
     * @brief Physical memory-mapped register range.
     */
    CNOR_RESOURCE_MMIO = 1,
    /**
     * @brief Port I/O address range.
     */
    CNOR_RESOURCE_IOPORT,
    /**
     * @brief Controller-local interrupt line.
     */
    CNOR_RESOURCE_IRQ,
    /**
     * @brief Fixed input clock frequency.
     */
    CNOR_RESOURCE_CLOCK
};
/**
 * @brief Alias for a resource kind.
 */
typedef enum cnor_resource_kind cnor_resource_kind_t;

#endif /* CNOR_DEVICE_RESOURCE_KIND_H */
