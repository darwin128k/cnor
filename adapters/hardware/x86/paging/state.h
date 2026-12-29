/**
 * @file
 * @brief Caller-owned legacy page-table storage.
 */
#ifndef CNOR_X86_PAGING_STATE_H
#define CNOR_X86_PAGING_STATE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief One non-PAE, supervisor-only address space.
 *
 * Directory and pool addresses must be identity-mapped while active.
 */
struct cnor_x86_paging
{
    /**
     * @brief Borrowed aligned directory of 1024 entries.
     */
    volatile uint32_t *directory;
    /**
     * @brief Borrowed contiguous pool of aligned page tables.
     */
    volatile uint32_t *tables;
    /**
     * @brief Number of table pages in the pool.
     */
    size_t capacity;
    /**
     * @brief Number of committed table pages; tables are not reclaimed individually.
     */
    size_t used;
    /**
     * @brief Whether this directory is currently installed on the CPU.
     */
    bool active;
};
/**
 * @brief Alias for native paging state.
 */
typedef struct cnor_x86_paging cnor_x86_paging_t;
#endif
