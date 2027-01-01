/**
 * @file
 * @brief Mount, open and access files without knowing the filesystem or medium.
 */
#ifndef CNOR_FS_VFS_H
#define CNOR_FS_VFS_H

#include "cnor/fs/vfs/state.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Initialize an empty serialized VFS namespace.
 * @param[out] vfs Fresh namespace state.
 * @param[out] mounts Stable caller-owned mount pointer array.
 * @param[in] capacity Nonzero mount capacity.
 * @return true on valid initialization.
 */
lh_bool_t
cnor_fs_vfs_init(cnor_fs_vfs_t *vfs, cnor_fs_vfs_mount_t **mounts, lh_usize_t capacity);

/**
 * @brief Mount a fully initialized provider at a unique single component.
 * @param[in,out] vfs Initialized serialized namespace.
 * @param[in,out] mount Stable zero-initialized mount storage.
 * @param[in] name Borrowed nonempty canonical mount name, no slash.
 * @param[in] fs Borrowed provider live until unmount.
 * @return true if mounted.
 */
lh_bool_t
cnor_fs_vfs_mount(cnor_fs_vfs_t *vfs, cnor_fs_vfs_mount_t *mount, const char *name,
                  const cnor_fs_t *fs);

/**
 * @brief Withdraw a mount only when it has no live open files.
 * @param[in,out] mount Stable live mount.
 * @return true if withdrawn, false when busy or invalid.
 */
lh_bool_t
cnor_fs_vfs_unmount(cnor_fs_vfs_mount_t *mount);

/**
 * @brief Open an existing file by canonical absolute /mount/path name.
 * @param[in,out] vfs Initialized serialized namespace.
 * @param[in] path Readable terminated absolute file path.
 * @param[in] mode Requested access mode.
 * @param[in,out] file Stable zero-initialized, unopened file storage.
 * @return true if opened, false on missing mount, file or denied mode.
 */
lh_bool_t
cnor_fs_vfs_open(cnor_fs_vfs_t *vfs, const char *path, cnor_fs_mode_t mode,
                 cnor_fs_vfs_file_t *file);

/**
 * @brief Close a tracked file before releasing its caller-owned storage.
 * @param[in,out] file Stable open file.
 * @return true after close; failed provider close retains the live file.
 */
lh_bool_t
cnor_fs_vfs_close(cnor_fs_vfs_file_t *file);

/**
 * @brief Read at the file cursor, advancing only after successful transfer.
 * @param[in,out] file Live readable file.
 * @param[out] data Writable buffer of size bytes.
 * @param[in] size Maximum requested bytes, zero accepted.
 * @param[out] actual Transferred bytes, unchanged on failure.
 * @return true on success, including EOF with actual zero.
 */
lh_bool_t
cnor_fs_vfs_read(cnor_fs_vfs_file_t *file, lh_u8_t *data, lh_usize_t size, lh_usize_t *actual);

/**
 * @brief Write at the file cursor, advancing only after successful transfer.
 * @param[in,out] file Live writable file.
 * @param[in] data Readable source of size bytes.
 * @param[in] size Requested bytes, zero accepted.
 * @param[out] actual Transferred bytes, unchanged on failure.
 * @return true on success; failed writes may already modify provider data.
 */
lh_bool_t
cnor_fs_vfs_write(cnor_fs_vfs_file_t *file, const lh_u8_t *data, lh_usize_t size,
                  lh_usize_t *actual);

/**
 * @brief Set the byte cursor of a tracked file, without extending it.
 * @param[in,out] file Live tracked file.
 * @param[in] offset New byte offset.
 * @return true on success; the provider validates subsequent operations.
 */
lh_bool_t
cnor_fs_vfs_seek(cnor_fs_vfs_file_t *file, lh_u64_t offset);

/**
 * @brief Query the current cursor of a tracked open file.
 * @param[in] file Live tracked file.
 * @param[out] offset Writable byte cursor, unchanged on failure.
 * @return true on success.
 */
lh_bool_t
cnor_fs_vfs_tell(const cnor_fs_vfs_file_t *file, lh_u64_t *offset);

/**
 * @brief Query current file size through the mounted provider.
 * @param[in] file Live tracked file.
 * @param[out] bytes Writable size in bytes, unchanged on failure.
 * @return true on success.
 */
lh_bool_t
cnor_fs_vfs_size(const cnor_fs_vfs_file_t *file, lh_u64_t *bytes);

/**
 * @brief Query metadata of an existing path through the mounted provider.
 * @param[in] vfs Initialized serialized namespace.
 * @param[in] path Readable terminated absolute path.
 * @param[out] metadata Writable metadata, unchanged on failure.
 * @return true when the provider reported metadata for the path.
 *
 * The provider must support metadata queries. A mount without that
 * operation reports no metadata.
 */
lh_bool_t
cnor_fs_vfs_stat(cnor_fs_vfs_t *vfs, const char *path, cnor_fs_metadata_t *metadata);

/**
 * @brief Read one entry of a directory through the mounted provider.
 * @param[in] vfs Initialized serialized namespace.
 * @param[in] path Readable terminated absolute directory path.
 * @param[in] index Zero-based position of the entry within the directory.
 * @param[out] entry Writable entry, unchanged on failure.
 * @return true when the provider reported the entry.
 *
 * The provider must support directory listings. A position beyond the last
 * entry reports no entry, which ends the listing.
 */
lh_bool_t
cnor_fs_vfs_readdir(cnor_fs_vfs_t *vfs, const char *path, lh_usize_t index, cnor_fs_entry_t *entry);

/**
 * @brief Create one empty regular file in an existing directory.
 * @param[in] vfs Initialized serialized namespace.
 * @param[in] path Readable terminated absolute path that does not exist yet.
 * @return true once the file exists; false also if the provider cannot create files.
 */
lh_bool_t
cnor_fs_vfs_create(cnor_fs_vfs_t *vfs, const char *path);

/**
 * @brief Remove one regular file or one empty directory.
 * @param[in] vfs Initialized serialized namespace.
 * @param[in] path Readable terminated absolute path, not a mount itself.
 * @return true once the entry is gone; false also if the provider cannot remove, or if
 * the file is open.
 */
lh_bool_t
cnor_fs_vfs_remove(cnor_fs_vfs_t *vfs, const char *path);

/**
 * @brief Create one empty directory in an existing directory.
 * @param[in] vfs Initialized serialized namespace.
 * @param[in] path Readable terminated absolute path that does not exist yet.
 * @return true once the directory exists; false also if the provider cannot create any.
 */
lh_bool_t
cnor_fs_vfs_mkdir(cnor_fs_vfs_t *vfs, const char *path);

/**
 * @brief Give a file or a directory another name within its mounted volume.
 * @param[in] vfs Initialized serialized namespace.
 * @param[in] from Readable terminated absolute path of the entry.
 * @param[in] to Readable terminated absolute path that does not exist yet.
 * @return true once only the new name is left; false also for paths on two volumes,
 * for an open file, or if the provider cannot rename.
 */
lh_bool_t
cnor_fs_vfs_rename(cnor_fs_vfs_t *vfs, const char *from, const char *to);

/**
 * @brief Set the length of a tracked writable file.
 * @param[in,out] file Live tracked file with write access.
 * @param[in] size New length in bytes; added bytes read as zero.
 * @return true once the length is stored; false also if the provider keeps lengths fixed.
 *
 * The cursor does not move, even if it is beyond the new end afterwards.
 */
lh_bool_t
cnor_fs_vfs_resize(cnor_fs_vfs_file_t *file, lh_u64_t size);

#endif /* CNOR_FS_VFS_H */
