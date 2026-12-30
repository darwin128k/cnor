/**
 * @file
 * @brief Mount, open and access files without knowing the filesystem or medium.
 */
#ifndef CNOR_VFS_H
#define CNOR_VFS_H

#include "cnor/vfs/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an empty serialized VFS namespace.
 * @param[out] vfs Fresh namespace state.
 * @param[out] mounts Stable caller-owned mount pointer array.
 * @param[in] capacity Nonzero mount capacity.
 * @return true on valid initialization.
 */
cnor_bool_t
cnor_vfs_init(cnor_vfs_t *vfs, cnor_vfs_mount_t **mounts, cnor_size_t capacity);

/**
 * @brief Mount a fully initialized provider at a unique single component.
 * @param[in,out] vfs Initialized serialized namespace.
 * @param[in,out] mount Stable zero-initialized mount storage.
 * @param[in] name Borrowed nonempty canonical mount name, no slash.
 * @param[in] fs Borrowed provider live until unmount.
 * @return true if mounted.
 */
cnor_bool_t
cnor_vfs_mount(cnor_vfs_t *vfs, cnor_vfs_mount_t *mount, const char *name, const cnor_fs_t *fs);

/**
 * @brief Withdraw a mount only when it has no live open files.
 * @param[in,out] mount Stable live mount.
 * @return true if withdrawn, false when busy or invalid.
 */
cnor_bool_t
cnor_vfs_unmount(cnor_vfs_mount_t *mount);

/**
 * @brief Open an existing file by canonical absolute /mount/path name.
 * @param[in,out] vfs Initialized serialized namespace.
 * @param[in] path Readable terminated absolute file path.
 * @param[in] mode Requested access mode.
 * @param[in,out] file Stable zero-initialized, unopened file storage.
 * @return true if opened, false on missing mount, file or denied mode.
 */
cnor_bool_t
cnor_vfs_open(cnor_vfs_t *vfs, const char *path, cnor_fs_mode_t mode, cnor_vfs_file_t *file);

/**
 * @brief Close a tracked file before releasing its caller-owned storage.
 * @param[in,out] file Stable open file.
 * @return true after close; failed provider close retains the live file.
 */
cnor_bool_t
cnor_vfs_close(cnor_vfs_file_t *file);

/**
 * @brief Read at the file cursor, advancing only after successful transfer.
 * @param[in,out] file Live readable file.
 * @param[out] data Writable buffer of size bytes.
 * @param[in] size Maximum requested bytes, zero accepted.
 * @param[out] actual Transferred bytes, unchanged on failure.
 * @return true on success, including EOF with actual zero.
 */
cnor_bool_t
cnor_vfs_read(cnor_vfs_file_t *file, cnor_uint8_t *data, cnor_size_t size, cnor_size_t *actual);

/**
 * @brief Write at the file cursor, advancing only after successful transfer.
 * @param[in,out] file Live writable file.
 * @param[in] data Readable source of size bytes.
 * @param[in] size Requested bytes, zero accepted.
 * @param[out] actual Transferred bytes, unchanged on failure.
 * @return true on success; failed writes may already modify provider data.
 */
cnor_bool_t
cnor_vfs_write(cnor_vfs_file_t *file, const cnor_uint8_t *data, cnor_size_t size,
               cnor_size_t *actual);

/**
 * @brief Set the byte cursor of a tracked file, without extending it.
 * @param[in,out] file Live tracked file.
 * @param[in] offset New byte offset.
 * @return true on success; the provider validates subsequent operations.
 */
cnor_bool_t
cnor_vfs_seek(cnor_vfs_file_t *file, cnor_uint64_t offset);

/**
 * @brief Query the current cursor of a tracked open file.
 * @param[in] file Live tracked file.
 * @param[out] offset Writable byte cursor, unchanged on failure.
 * @return true on success.
 */
cnor_bool_t
cnor_vfs_tell(const cnor_vfs_file_t *file, cnor_uint64_t *offset);

/**
 * @brief Query current file size through the mounted provider.
 * @param[in] file Live tracked file.
 * @param[out] bytes Writable size in bytes, unchanged on failure.
 * @return true on success.
 */
cnor_bool_t
cnor_vfs_size(const cnor_vfs_file_t *file, cnor_uint64_t *bytes);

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
cnor_bool_t
cnor_vfs_stat(cnor_vfs_t *vfs, const char *path, cnor_fs_metadata_t *metadata);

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
cnor_bool_t
cnor_vfs_readdir(cnor_vfs_t *vfs, const char *path, cnor_size_t index, cnor_fs_entry_t *entry);

#endif /* CNOR_VFS_H */
