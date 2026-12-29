/**
 * @file
 * @brief FAT16 cluster addresses and exact finite chain validation.
 */
#ifndef CNOR_FAT16_CHAIN_H
#define CNOR_FAT16_CHAIN_H
#include "adapters/storage/fat16/fat16.h"

/**
 * @brief Test whether a cluster references an accessible data region.
 * @param[in] volume Validated geometry.
 * @param[in] cluster Cluster number.
 * @return true for an allocated-data address, not a reserved marker.
 */
bool
cnor_fat16_valid_cluster(const cnor_fat16_t *volume, uint16_t cluster);

/**
 * @brief Resolve a cluster to a checked relative byte offset.
 * @param[in] volume Validated geometry.
 * @param[in] cluster Previously validated data cluster.
 * @return Offset of the cluster.
 */
uint64_t
cnor_fat16_cluster_offset(const cnor_fat16_t *volume, uint16_t cluster);

/**
 * @brief Read an allocation entry and require agreement between its copies.
 * @param[in] volume Live volume.
 * @param[in] cluster Valid data cluster.
 * @param[out] next Next cluster or end marker.
 * @return true for readable matching entries and a supported successor.
 */
bool
cnor_fat16_next_cluster(const cnor_fat16_t *volume, uint16_t cluster, uint16_t *next);

/**
 * @brief Validate a finite chain before exposing any of its file data.
 * @param[in] volume Live volume.
 * @param[in] first First cluster of a nonempty chain.
 * @param[in] expected Exact length in clusters, or zero for a directory.
 * @param[out] count Verified chain length.
 * @return true for a terminating chain with the requested length.
 */
bool
cnor_fat16_chain_length(const cnor_fat16_t *volume, uint16_t first, uint32_t expected,
                        uint32_t *count);
#endif
