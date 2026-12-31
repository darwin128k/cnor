/**
 * @file
 * @brief Transport-independent device resource kinds.
 */
#ifndef CNOR_DEV_RESOURCE_KIND_H
#define CNOR_DEV_RESOURCE_KIND_H

/**
 * @brief Resources already translated into the platform's address domains.
 */
enum cnor_dev_resource_kind
{
    /**
     * @brief Physical memory-mapped register range.
     */
    CNOR_DEV_RESOURCE_MMIO = 1,
    /**
     * @brief Port I/O address range.
     */
    CNOR_DEV_RESOURCE_IOPORT,
    /**
     * @brief Controller-local interrupt line.
     */
    CNOR_DEV_RESOURCE_IRQ,
    /**
     * @brief Fixed input clock frequency.
     */
    CNOR_DEV_RESOURCE_CLOCK
};
/**
 * @brief Alias for a resource kind.
 */
typedef enum cnor_dev_resource_kind cnor_dev_resource_kind_t;

#endif /* CNOR_DEV_RESOURCE_KIND_H */
