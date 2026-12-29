/**
 * @file
 * @brief A virtual address translation and its writable permission.
 */
#ifndef CNOR_MEMORY_VIRTUAL_MAPPING_H
#define CNOR_MEMORY_VIRTUAL_MAPPING_H
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Physical address and write permission for a readable mapping.
 *
 * This first contract does not express execution or privilege permissions.
 */
struct cnor_virtual_mapping
{
    /**
     * @brief Physical byte address, including any requested page offset.
     */
    uint64_t physical;
    /**
     * @brief Whether writes through the mapping are permitted.
     */
    bool writable;
};
/**
 * @brief Alias for a virtual translation.
 */
typedef struct cnor_virtual_mapping cnor_virtual_mapping_t;
#endif
