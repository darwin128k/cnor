/**
 * @file
 * @brief Allocate and release data clusters of a writable FAT volume.
 */
#ifndef CNOR_FS_FAT_ALLOCATION_H
#define CNOR_FS_FAT_ALLOCATION_H

#include "cnor/fs/fat.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Write one allocation entry into every checked copy.
 * @param[in] volume Live writable volume.
 * @param[in] cluster Valid data cluster.
 * @param[in] value Successor, zero for a free cluster or CNOR_FS_FAT_CHAIN_END.
 * @return true after complete writes; copies can differ after an I/O failure.
 */
lh_bool_t
cnor_fs_fat_allocation_set(const cnor_fs_fat_t *volume, lh_u32_t cluster, lh_u32_t value);

/**
 * @brief Allocate zero-filled clusters and append them to a chain.
 * @param[in] volume Live writable volume.
 * @param[in] last Last cluster of the chain to extend, or zero to start a new one.
 * @param[in] count Nonzero number of clusters.
 * @param[out] first First added cluster, unchanged on failure.
 * @return true on success; on failure the clusters are released again.
 *
 * The new clusters are complete and flushed before the old chain refers to them.
 * An interruption can therefore lose clusters but never expose foreign data.
 */
lh_bool_t
cnor_fs_fat_allocation_append(const cnor_fs_fat_t *volume, lh_u32_t last, lh_u32_t count,
                              lh_u32_t *first);

/**
 * @brief Release a chain that nothing refers to any more.
 * @param[in] volume Live writable volume.
 * @param[in] first First cluster of the chain.
 * @return true once the whole chain is free.
 */
lh_bool_t
cnor_fs_fat_allocation_release(const cnor_fs_fat_t *volume, lh_u32_t first);

/**
 * @brief Take back clusters that were appended to a chain.
 * @param[in] volume Live writable volume.
 * @param[in] last Cluster that becomes the last one again, or zero if there was none.
 * @param[in] first First cluster to release.
 * @return true once the chain ends at its former last cluster and the rest is free.
 */
lh_bool_t
cnor_fs_fat_allocation_cut(const cnor_fs_fat_t *volume, lh_u32_t last, lh_u32_t first);

#endif /* CNOR_FS_FAT_ALLOCATION_H */
