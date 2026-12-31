/**
 * @file
 * @brief Caller-owned physical allocator state.
 */
#ifndef CNOR_MEMORY_PHYSICAL_STATE_H
#define CNOR_MEMORY_PHYSICAL_STATE_H

#include "cnor/memory/physical/page.h"
#include "cnor/memory/span.h"
#include "cnor/types/size.h"

/**
 * @brief Live state of one bounded page allocator.
 *
 * Only the allocator modifies these fields. The caller serializes access.
 */
struct cnor_physical
{
    /**
     * @brief Managed physical arena.
     */
    cnor_memory_span_t arena;
    /**
     * @brief Binary logarithm of the page size.
     */
    unsigned page_shift;
    /**
     * @brief Borrowed writable page state storage.
     */
    cnor_physical_page_t *pages;
    /**
     * @brief Number of slots actually used.
     */
    cnor_size_t page_count;
};
/**
 * @brief Alias for physical allocator state.
 */
typedef struct cnor_physical cnor_physical_t;

#endif /* CNOR_MEMORY_PHYSICAL_STATE_H */
