/**
 * @file
 * @brief Inode records and block mapping of an ext2 filesystem.
 */
#ifndef CNOR_EXT2_INODE_H
#define CNOR_EXT2_INODE_H

#include "adapters/storage/ext2/reader.h"
#include "adapters/storage/ext2/superblock.h"
#include "adapters/storage/ext2/format.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief One checked inode record.
 */
struct cnor_ext2_inode
{
    /**
     * @brief File mode and type.
     */
    cnor_uint16_t mode;
    /**
     * @brief Inode flags.
     */
    cnor_uint32_t flags;
    /**
     * @brief Length of the object in bytes.
     */
    cnor_uint64_t size;
    /**
     * @brief Number of hard links.
     */
    cnor_uint32_t links;
    /**
     * @brief Block pointers of the inode.
     */
    cnor_uint32_t blocks[CNOR_EXT2_INODE_BLOCKS];
};
/**
 * @brief Alias for one checked inode.
 */
typedef struct cnor_ext2_inode cnor_ext2_inode_t;

/**
 * @brief Read and validate one inode.
 * @param[in] reader Live volume view.
 * @param[in] super Checked filesystem geometry.
 * @param[in] number Inode number, one-based.
 * @param[out] result Writable inode, unchanged on failure.
 * @return true for a readable inode with supported flags.
 *
 * A compressed, encrypted, indexed or inline inode is rejected rather than
 * interpreted.
 */
cnor_bool_t
cnor_ext2_inode_read(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                     cnor_uint32_t number, cnor_ext2_inode_t *result);

/**
 * @brief Map one logical block of an object to its physical block.
 * @param[in] reader Live volume view.
 * @param[in] super Checked filesystem geometry.
 * @param[in] inode Checked inode of the object.
 * @param[in] logical Zero-based logical block index.
 * @param[out] physical Writable physical block, zero for a hole.
 * @return true when the mapping is known and supported.
 *
 * Direct blocks, one level of indirection and two levels of indirection are
 * supported. A third level is rejected instead of being followed.
 */
cnor_bool_t
cnor_ext2_inode_map(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                    const cnor_ext2_inode_t *inode, cnor_uint32_t logical, cnor_uint32_t *physical);

/**
 * @brief Report the kind of the object of one inode.
 * @param[in] inode Checked inode.
 * @param[out] directory Whether the object is a directory.
 * @return true for a regular file or a directory.
 *
 * A symbolic link or any other object kind is not supported.
 */
cnor_bool_t
cnor_ext2_inode_kind(const cnor_ext2_inode_t *inode, cnor_bool_t *directory);

#endif /* CNOR_EXT2_INODE_H */
