/**
 * @file
 * @brief Physical spans of the consumed Multiboot metadata.
 */
#ifndef CNOR_MULTIBOOT_STORAGE_H
#define CNOR_MULTIBOOT_STORAGE_H

#include "cnor/memory/span.h"

/**
 * @brief The physical metadata read by the current loader adapter.
 */
struct cnor_multiboot_storage
{
    /**
     * @brief Information header bytes consumed by the adapter.
     */
    cnor_memory_span_t information;
    /**
     * @brief Complete raw memory-map byte span.
     */
    cnor_memory_span_t map;
};
/**
 * @brief Alias for the consumed loader metadata spans.
 */
typedef struct cnor_multiboot_storage cnor_multiboot_storage_t;

#endif /* CNOR_MULTIBOOT_STORAGE_H */
