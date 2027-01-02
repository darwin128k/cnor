/**
 * @file
 * @brief Complete bounded VFS file read.
 */
#ifndef CNOR_FS_VFS_READ_H
#define CNOR_FS_VFS_READ_H

#include "cnor/fs/vfs/file.h"
#include "cnor/fs/vfs/read/status.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Read an entire nonempty file into exclusive caller-owned storage.
 * The file stays open and on success its cursor is at the end.
 * On failure the cursor and buffer may change; the count remains unchanged.
 * The file size and contents must remain stable for the duration of the read.
 * @param[in,out] file Live readable source file.
 * @param[out] scratch Writable disjoint buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Exact bytes read, unchanged on failure.
 * @return Status of the bounded read.
 */
cnor_fs_vfs_read_status_t
cnor_fs_vfs_read_all(cnor_fs_vfs_file_t *file, lh_u8_t *scratch, lh_usize_t capacity,
                     lh_usize_t *size);

#endif /* CNOR_FS_VFS_READ_H */
