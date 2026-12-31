/**
 * @file
 * @brief Bounded caller-owned process frame ownership table.
 */
#ifndef CNOR_PROCESS_PAGES_STATE_H
#define CNOR_PROCESS_PAGES_STATE_H

#include "cnor/process/pages/fill.h"
#include "cnor/process/pages/page.h"
#include "cnor/memory/physical.h"
#include "cnor/memory/virtual.h"
#include "cnor/types/size.h"

/**
 * @brief All private data, code and stack frames owned by one process.
 */
struct cnor_process_pages
{
    /**
     * @brief Borrowed physical allocator.
     */
    cnor_physical_t *physical;
    /**
     * @brief Borrowed inactive virtual space.
     */
    cnor_virtual_t *space;
    /**
     * @brief Borrowed writable ownership records.
     */
    cnor_process_page_t *slots;
    /**
     * @brief Maximum records.
     */
    cnor_size_t capacity;
    /**
     * @brief Number of allocated frames, including incomplete operations.
     */
    cnor_size_t count;
    /**
     * @brief Agreed physical and virtual page size in bytes.
     */
    cnor_size_t page_bytes;
    /**
     * @brief Native whole-frame initialization.
     */
    cnor_process_fill_fn_t fill;
    /**
     * @brief Borrowed native frame access context.
     */
    void *context;
};
/**
 * @brief Alias for a private process page set.
 */
typedef struct cnor_process_pages cnor_process_pages_t;

#endif /* CNOR_PROCESS_PAGES_STATE_H */
