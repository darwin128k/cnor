/**
 * @file
 * @brief Map complete file read results to the existing module status contract.
 */
#include "cnor/sys/module/image/file/read.h"
#include "cnor/fs/vfs/read.h"

cnor_status_t
cnor_sys_module_image_read_file(cnor_fs_vfs_file_t *file, lh_u8_t *scratch, lh_usize_t capacity,
                                lh_usize_t *size)
{
    const cnor_fs_vfs_read_status_t status = cnor_fs_vfs_read_all(file, scratch, capacity, size);
    if (status == CNOR_FS_VFS_READ_OK)
    {
        return CNOR_OK;
    }
    return status == CNOR_FS_VFS_READ_INVALID ? CNOR_INVALID : CNOR_LOAD_FAILED;
}
