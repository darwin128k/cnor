/**
 * @file
 * @brief Caller-owned ARM926 page-table storage for shared board probes.
 */
#ifndef CNOR_QEMU_ARM_MEMORY_ROOT_H
#define CNOR_QEMU_ARM_MEMORY_ROOT_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief One aligned native directory and bounded coarse-table pool.
 */
struct cnor_qemu_arm_root
{
    /**
     * @brief Aligned 16 KiB first-level directory.
     */
    cnor_uint32_t *directory;
    /**
     * @brief Aligned coarse table storage.
     */
    cnor_uint32_t *tables;
    /**
     * @brief Number of complete coarse tables in storage.
     */
    cnor_size_t count;
};
/**
 * @brief Alias for one native root's storage.
 */
typedef struct cnor_qemu_arm_root cnor_qemu_arm_root_t;

#endif /* CNOR_QEMU_ARM_MEMORY_ROOT_H */
