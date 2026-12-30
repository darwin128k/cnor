/**
 * @file
 * @brief Classification of physical memory ranges.
 *
 * The boot adapter provides the classification before entering the kernel.
 */

#ifndef CNOR_MEMORY_KIND_H
#define CNOR_MEMORY_KIND_H

/**
 * @brief Classification of physical memory ranges.
 * The boot adapter provides the classification before entering the kernel.
 */
enum cnor_memory_kind
{
    /**
     * @brief Usable physical memory.
     */
    CNOR_MEMORY_AVAILABLE = 1,
    /**
     * @brief Memory excluded from general allocation.
     */
    CNOR_MEMORY_RESERVED,
    /**
     * @brief Memory-mapped device region.
     */
    CNOR_MEMORY_DEVICE
};
/**
 * @brief Alias for the named enumeration.
 */
typedef enum cnor_memory_kind cnor_memory_kind_t;

#endif /* CNOR_MEMORY_KIND_H */
