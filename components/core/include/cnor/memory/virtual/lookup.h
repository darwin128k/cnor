/**
 * @file
 * @brief Backend operation for inspecting a page mapping.
 */
#ifndef CNOR_MEMORY_VIRTUAL_LOOKUP_H
#define CNOR_MEMORY_VIRTUAL_LOOKUP_H

#include "cnor/memory/virtual/mapping.h"
#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Inspect an aligned virtual page without accessing its contents.
 * @param[in] context Borrowed backend state.
 * @param[in] virtual_base Aligned virtual page base.
 * @param[out] mapping Writable result containing the aligned physical base.
 * @return true on a present mapping, false otherwise.
 */
typedef lh_bool_t (*cnor_virtual_lookup_fn_t)(void *context, lh_uint64_t virtual_base,
                                              cnor_virtual_mapping_t *mapping);

#endif /* CNOR_MEMORY_VIRTUAL_LOOKUP_H */
