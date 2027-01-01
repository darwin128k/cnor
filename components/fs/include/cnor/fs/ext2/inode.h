/**
 * @file
 * @brief Inode records and block mapping of an ext2 filesystem.
 */
#ifndef CNOR_FS_EXT2_INODE_H
#define CNOR_FS_EXT2_INODE_H

#include "cnor/fs/ext2/reader.h"
#include "cnor/fs/ext2/superblock.h"
#include "cnor/fs/ext2/format.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/timestamp.h"

/**
 * @brief One checked inode record.
 */
struct cnor_fs_ext2_inode
{
    /**
     * @brief File mode and type.
     */
    lh_u16_t mode;
    /**
     * @brief Inode flags.
     */
    lh_u32_t flags;
    /**
     * @brief Length of the object in bytes.
     */
    lh_u64_t size;
    /**
     * @brief Time of the last change of the contents, zero if it was never set.
     */
    lh_timestamp_t written;
    /**
     * @brief Number of hard links.
     */
    lh_u32_t links;
    /**
     * @brief Block pointers of the inode.
     */
    lh_u32_t blocks[CNOR_FS_EXT2_INODE_BLOCKS];
};
/**
 * @brief Alias for one checked inode.
 */
typedef struct cnor_fs_ext2_inode cnor_fs_ext2_inode_t;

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
lh_bool_t
cnor_fs_ext2_inode_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                        lh_u32_t number, cnor_fs_ext2_inode_t *result);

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
lh_bool_t
cnor_fs_ext2_inode_map(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                       const cnor_fs_ext2_inode_t *inode, lh_u32_t logical, lh_u32_t *physical);

/**
 * @brief Report the kind of the object of one inode.
 * @param[in] inode Checked inode.
 * @param[out] directory Whether the object is a directory.
 * @return true for a regular file or a directory.
 *
 * A symbolic link or any other object kind is not supported.
 */
lh_bool_t
cnor_fs_ext2_inode_kind(const cnor_fs_ext2_inode_t *inode, lh_bool_t *directory);

#endif /* CNOR_FS_EXT2_INODE_H */
