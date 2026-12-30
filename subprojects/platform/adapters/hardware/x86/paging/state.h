/**
 * @file
 * @brief Caller-owned legacy page-table storage.
 */
#ifndef CNOR_X86_PAGING_STATE_H
#define CNOR_X86_PAGING_STATE_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief One non-PAE, address space.
 *
 * Directory and pool addresses must be identity-mapped while active.
 */
struct cnor_x86_paging
{
    /**
     * @brief Borrowed aligned directory of 1024 entries.
     */
    volatile cnor_uint32_t *directory;
    /**
     * @brief Borrowed contiguous pool of aligned page tables.
     */
    volatile cnor_uint32_t *tables;
    /**
     * @brief Number of table pages in the pool.
     */
    cnor_size_t capacity;
    /**
     * @brief Number of committed table pages; tables are not reclaimed individually.
     */
    cnor_size_t used;
    /**
     * @brief Whether this directory is currently installed on the CPU.
     */
    cnor_bool_t active;
};
/**
 * @brief Alias for native paging state.
 */
typedef struct cnor_x86_paging cnor_x86_paging_t;

#endif /* CNOR_X86_PAGING_STATE_H */
