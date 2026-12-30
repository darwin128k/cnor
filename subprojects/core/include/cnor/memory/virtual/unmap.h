/**
 * @file
 * @brief Backend operation for removing a page mapping.
 */
#ifndef CNOR_MEMORY_VIRTUAL_UNMAP_H
#define CNOR_MEMORY_VIRTUAL_UNMAP_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Remove an existing page mapping and invalidate stale translations.
 * @param[in,out] context Borrowed backend state.
 * @param[in] virtual_base Aligned virtual page base.
 * @return true on removal, false if unmapped or unsupported.
 */
typedef cnor_bool_t (*cnor_virtual_unmap_fn_t)(void *context, cnor_uint64_t virtual_base);

#endif /* CNOR_MEMORY_VIRTUAL_UNMAP_H */
