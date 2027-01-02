/**
 * @file
 * @brief Complete bounded file read including short transfers.
 */
#include "cnor/fs/vfs/read.h"
#include "cnor/fs/vfs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

cnor_fs_vfs_read_status_t
cnor_fs_vfs_read_all(cnor_fs_vfs_file_t *file, lh_u8_t *scratch, lh_usize_t capacity,
                     lh_usize_t *size)
{
    lh_u64_t length;
    if (!scratch || !size || !cnor_fs_vfs_size(file, &length) || !length || length > capacity ||
        !cnor_fs_vfs_seek(file, 0))
    {
        return CNOR_FS_VFS_READ_INVALID;
    }
    lh_usize_t read = 0;
    while (read < (lh_usize_t)length)
    {
        lh_usize_t actual;
        if (!cnor_fs_vfs_read(file, scratch + read, (lh_usize_t)length - read, &actual) ||
            !actual || actual > (lh_usize_t)length - read)
        {
            return CNOR_FS_VFS_READ_FAILED;
        }
        read += actual;
    }
    *size = read;
    return CNOR_FS_VFS_READ_OK;
}
