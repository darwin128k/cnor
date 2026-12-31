/**
 * @file
 * @brief Caller-owned legacy page-table storage.
 */
#ifndef CNOR_X86_PAGING_STATE_H
#define CNOR_X86_PAGING_STATE_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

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
    volatile lh_uint32_t *directory;
    /**
     * @brief Borrowed contiguous pool of aligned page tables.
     */
    volatile lh_uint32_t *tables;
    /**
     * @brief Number of table pages in the pool.
     */
    lh_size_t capacity;
    /**
     * @brief Number of committed table pages; tables are not reclaimed individually.
     */
    lh_size_t used;
    /**
     * @brief Whether this directory is currently installed on the CPU.
     */
    lh_bool_t active;
};
/**
 * @brief Alias for native paging state.
 */
typedef struct cnor_x86_paging cnor_x86_paging_t;

#endif /* CNOR_X86_PAGING_STATE_H */
