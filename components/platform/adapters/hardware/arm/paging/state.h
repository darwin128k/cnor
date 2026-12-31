/**
 * @file
 * @brief Caller-owned ARM coarse page-table storage.
 */
#ifndef CNOR_ARM_PAGING_STATE_H
#define CNOR_ARM_PAGING_STATE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief One ARMv5 coarse-table, address space.
 *
 * Directory and pool addresses must be identity-mapped while active.
 */
struct cnor_arm_paging
{
    /**
     * @brief Borrowed aligned directory of 4096 entries.
     */
    volatile lh_u32_t *directory;
    /**
     * @brief Borrowed contiguous pool of aligned page tables.
     */
    volatile lh_u32_t *tables;
    /**
     * @brief Number of coarse tables in the pool.
     */
    lh_usize_t capacity;
    /**
     * @brief Number of committed coarse tables; tables are not reclaimed individually.
     */
    lh_usize_t used;
    /**
     * @brief Whether this directory is currently installed on the CPU.
     */
    lh_bool_t active;
};
/**
 * @brief Alias for native paging state.
 */
typedef struct cnor_arm_paging cnor_arm_paging_t;

#endif /* CNOR_ARM_PAGING_STATE_H */
