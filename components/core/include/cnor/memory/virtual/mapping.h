/**
 * @file
 * @brief A virtual address translation and its access permissions.
 */
#ifndef CNOR_MEMORY_VIRTUAL_MAPPING_H
#define CNOR_MEMORY_VIRTUAL_MAPPING_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Physical address and permissions for a readable mapping.
 *
 * Write permission describes the specified access scope; execution permission
 * is not expressed. A user-readable mapping may permit kernel writes even
 * when user writes are denied.
 */
struct cnor_virtual_mapping
{
    /**
     * @brief Physical byte address, including any requested page offset.
     */
    cnor_uint64_t physical;
    /**
     * @brief Whether writes through the mapping are permitted.
     */
    cnor_bool_t writable;
    /**
     * @brief Whether user-mode reads are permitted.
     */
    cnor_bool_t user;
};
/**
 * @brief Alias for a virtual translation.
 */
typedef struct cnor_virtual_mapping cnor_virtual_mapping_t;

#endif /* CNOR_MEMORY_VIRTUAL_MAPPING_H */
