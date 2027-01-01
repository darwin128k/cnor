/**
 * @file
 * @brief FAT cluster addresses and exact finite chain validation.
 */
#ifndef CNOR_FS_FAT_CHAIN_H
#define CNOR_FS_FAT_CHAIN_H

#include "cnor/fs/fat.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Test whether a cluster references an accessible data region.
 * @param[in] volume Validated geometry.
 * @param[in] cluster Cluster number.
 * @return true for an allocated-data address, not a reserved marker.
 */
lh_bool_t
cnor_fs_fat_valid_cluster(const cnor_fs_fat_t *volume, lh_u32_t cluster);

/**
 * @brief Resolve a cluster to a checked relative byte offset.
 * @param[in] volume Validated geometry.
 * @param[in] cluster Previously validated data cluster.
 * @return Offset of the cluster.
 */
lh_u64_t
cnor_fs_fat_cluster_offset(const cnor_fs_fat_t *volume, lh_u32_t cluster);

/**
 * @brief Read a raw allocation entry and require agreement between its copies.
 * @param[in] volume Live volume.
 * @param[in] cluster Valid data cluster.
 * @param[out] value Defined bits of the entry, zero for a free cluster.
 * @return true for readable matching entries.
 */
lh_bool_t
cnor_fs_fat_allocation(const cnor_fs_fat_t *volume, lh_u32_t cluster, lh_u32_t *value);

/**
 * @brief Read an allocation entry and require agreement between its copies.
 * @param[in] volume Live volume.
 * @param[in] cluster Valid data cluster.
 * @param[out] next Next cluster or normalized CNOR_FS_FAT_CHAIN_END marker.
 * @return true for readable matching entries and a supported successor.
 */
lh_bool_t
cnor_fs_fat_next_cluster(const cnor_fs_fat_t *volume, lh_u32_t cluster, lh_u32_t *next);

/**
 * @brief Validate a finite chain before exposing any of its file data.
 * @param[in] volume Live volume.
 * @param[in] first First cluster of a nonempty chain.
 * @param[in] expected Exact length in clusters, or zero for a directory.
 * @param[out] count Verified chain length.
 * @return true for a terminating chain with the requested length.
 */
lh_bool_t
cnor_fs_fat_chain_length(const cnor_fs_fat_t *volume, lh_u32_t first, lh_u32_t expected,
                         lh_u32_t *count);
/**
 * @brief Find the data cluster containing a byte offset in a validated finite chain.
 * @param[in] volume Live volume.
 * @param[in] first Verified first cluster.
 * @param[in] offset In-file byte offset.
 * @param[out] cluster Writable cluster number, unchanged on failure.
 * @return true for a readable valid cluster at the requested offset.
 */
lh_bool_t
cnor_fs_fat_chain_seek(const cnor_fs_fat_t *volume, lh_u32_t first, lh_u32_t offset,
                       lh_u32_t *cluster);

/**
 * @brief Find the data cluster of an open file, starting at the last visited one if possible.
 * Consecutive transfers therefore do not follow the chain from its beginning.
 * @param[in] volume Live volume.
 * @param[in,out] slot Open file, which remembers the cluster that was found.
 * @param[in] offset In-file byte offset below the file length.
 * @param[out] cluster Writable cluster number, unchanged on failure.
 * @return true for a readable valid cluster at the requested offset.
 */
lh_bool_t
cnor_fs_fat_chain_resume(const cnor_fs_fat_t *volume, cnor_fs_fat_slot_t *slot, lh_u32_t offset,
                         lh_u32_t *cluster);

#endif /* CNOR_FS_FAT_CHAIN_H */
