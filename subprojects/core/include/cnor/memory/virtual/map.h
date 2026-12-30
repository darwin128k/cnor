/**
 * @file
 * @brief Backend operation for installing a page mapping.
 */
#ifndef CNOR_MEMORY_VIRTUAL_MAP_H
#define CNOR_MEMORY_VIRTUAL_MAP_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Install a readable page without replacing an existing translation.
 * @param[in,out] context Borrowed backend state.
 * @param[in] virtual_base Aligned virtual page base.
 * @param[in] physical_base Aligned physical page base.
 * @param[in] writable Whether writes are permitted.
 * @param[in] user Whether user-mode access is allowed.
 * @return true on success, false without changing existing mappings on failure.
 */
typedef cnor_bool_t (*cnor_virtual_map_fn_t)(void *context, cnor_uint64_t virtual_base,
                                             cnor_uint64_t physical_base, cnor_bool_t writable,
                                             cnor_bool_t user);

#endif /* CNOR_MEMORY_VIRTUAL_MAP_H */
