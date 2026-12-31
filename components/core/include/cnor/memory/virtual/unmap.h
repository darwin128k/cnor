/**
 * @file
 * @brief Backend operation for removing a page mapping.
 */
#ifndef CNOR_MEMORY_VIRTUAL_UNMAP_H
#define CNOR_MEMORY_VIRTUAL_UNMAP_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Remove an existing page mapping and invalidate stale translations.
 * @param[in,out] context Borrowed backend state.
 * @param[in] virtual_base Aligned virtual page base.
 * @return true on removal, false if unmapped or unsupported.
 */
typedef lh_bool_t (*cnor_virtual_unmap_fn_t)(void *context, lh_u64_t virtual_base);

#endif /* CNOR_MEMORY_VIRTUAL_UNMAP_H */
