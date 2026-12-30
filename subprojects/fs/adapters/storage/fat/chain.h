/**
 * @file
 * @brief FAT cluster addresses and exact finite chain validation.
 */
#ifndef CNOR_FAT_CHAIN_H
#define CNOR_FAT_CHAIN_H

#include "adapters/storage/fat/fat.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Test whether a cluster references an accessible data region.
 * @param[in] volume Validated geometry.
 * @param[in] cluster Cluster number.
 * @return true for an allocated-data address, not a reserved marker.
 */
cnor_bool_t
cnor_fat_valid_cluster(const cnor_fat_t *volume, cnor_uint32_t cluster);

/**
 * @brief Resolve a cluster to a checked relative byte offset.
 * @param[in] volume Validated geometry.
 * @param[in] cluster Previously validated data cluster.
 * @return Offset of the cluster.
 */
cnor_uint64_t
cnor_fat_cluster_offset(const cnor_fat_t *volume, cnor_uint32_t cluster);

/**
 * @brief Read an allocation entry and require agreement between its copies.
 * @param[in] volume Live volume.
 * @param[in] cluster Valid data cluster.
 * @param[out] next Next cluster or normalized CNOR_FAT_CHAIN_END marker.
 * @return true for readable matching entries and a supported successor.
 */
cnor_bool_t
cnor_fat_next_cluster(const cnor_fat_t *volume, cnor_uint32_t cluster, cnor_uint32_t *next);

/**
 * @brief Validate a finite chain before exposing any of its file data.
 * @param[in] volume Live volume.
 * @param[in] first First cluster of a nonempty chain.
 * @param[in] expected Exact length in clusters, or zero for a directory.
 * @param[out] count Verified chain length.
 * @return true for a terminating chain with the requested length.
 */
cnor_bool_t
cnor_fat_chain_length(const cnor_fat_t *volume, cnor_uint32_t first, cnor_uint32_t expected,
                      cnor_uint32_t *count);
/**
 * @brief Find the data cluster containing a byte offset in a validated finite chain.
 * @param[in] volume Live volume.
 * @param[in] first Verified first cluster.
 * @param[in] offset In-file byte offset.
 * @param[out] cluster Writable cluster number, unchanged on failure.
 * @return true for a readable valid cluster at the requested offset.
 */
cnor_bool_t
cnor_fat_chain_seek(const cnor_fat_t *volume, cnor_uint32_t first, cnor_uint32_t offset,
                    cnor_uint32_t *cluster);

#endif /* CNOR_FAT_CHAIN_H */
