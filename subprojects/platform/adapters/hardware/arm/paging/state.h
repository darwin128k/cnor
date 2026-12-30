/**
 * @file
 * @brief Caller-owned ARM coarse page-table storage.
 */
#ifndef CNOR_ARM_PAGING_STATE_H
#define CNOR_ARM_PAGING_STATE_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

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
    volatile cnor_uint32_t *directory;
    /**
     * @brief Borrowed contiguous pool of aligned page tables.
     */
    volatile cnor_uint32_t *tables;
    /**
     * @brief Number of coarse tables in the pool.
     */
    cnor_size_t capacity;
    /**
     * @brief Number of committed coarse tables; tables are not reclaimed individually.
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
typedef struct cnor_arm_paging cnor_arm_paging_t;

#endif /* CNOR_ARM_PAGING_STATE_H */
