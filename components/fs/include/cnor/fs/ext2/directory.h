/**
 * @file
 * @brief Linear directory entries of an ext2 filesystem.
 */
#ifndef CNOR_FS_EXT2_DIRECTORY_H
#define CNOR_FS_EXT2_DIRECTORY_H

#include "cnor/fs/ext2/inode.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Maximum length of one directory entry name in bytes.
 */
#ifndef CNOR_FS_EXT2_NAME_MAX
#    define CNOR_FS_EXT2_NAME_MAX 255u
#endif /* CNOR_FS_EXT2_NAME_MAX */

/**
 * @brief One live entry of a linear directory.
 */
struct cnor_fs_ext2_dirent
{
    /**
     * @brief Inode number of the entry.
     */
    lh_u32_t inode;
    /**
     * @brief File type stored in the entry.
     */
    lh_u8_t file_type;
    /**
     * @brief Length of the name in bytes.
     */
    lh_usize_t name_length;
    /**
     * @brief Name of the entry, without a terminator.
     */
    char name[CNOR_FS_EXT2_NAME_MAX];
};
/**
 * @brief Alias for one live directory entry.
 */
typedef struct cnor_fs_ext2_dirent cnor_fs_ext2_dirent_t;

/**
 * @brief Read the next live entry of a linear directory.
 * @param[in] reader Live volume view.
 * @param[in] super Checked filesystem geometry.
 * @param[in] directory Checked inode of the directory.
 * @param[in,out] offset Byte offset inside the directory, advanced on success.
 * @param[out] result Writable entry, unchanged on failure.
 * @return true when a live entry was reported.
 *
 * Entries without an inode, the links to the current and the parent
 * directory and malformed records are not reported.
 */
lh_bool_t
cnor_fs_ext2_directory_next(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, lh_u64_t *offset,
                            cnor_fs_ext2_dirent_t *result);

/**
 * @brief Read one live entry of a linear directory by its position.
 * @param[in] reader Live volume view.
 * @param[in] super Checked filesystem geometry.
 * @param[in] directory Checked inode of the directory.
 * @param[in] index Zero-based position among the live entries.
 * @param[out] result Writable entry, unchanged on failure.
 * @return true when the entry exists and was reported.
 */
lh_bool_t
cnor_fs_ext2_directory_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, lh_usize_t index,
                            cnor_fs_ext2_dirent_t *result);

/**
 * @brief Find one live entry of a linear directory by its name.
 * @param[in] reader Live volume view.
 * @param[in] super Checked filesystem geometry.
 * @param[in] directory Checked inode of the directory.
 * @param[in] name Name bytes of the wanted entry.
 * @param[in] length Length of the name in bytes.
 * @param[out] result Writable entry, unchanged on failure.
 * @return true when an entry with that exact name was reported.
 */
lh_bool_t
cnor_fs_ext2_directory_find(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, const char *name,
                            lh_usize_t length, cnor_fs_ext2_dirent_t *result);

#endif /* CNOR_FS_EXT2_DIRECTORY_H */
