/**
 * @file
 * @brief Bounded complete image read, independent of the authentication policy.
 */
#include "cnor/sys/module/image/file/read.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

cnor_status_t
cnor_sys_module_image_read_file(cnor_fs_vfs_file_t *file, lh_u8_t *scratch, lh_usize_t capacity,
                                lh_usize_t *size)
{
    lh_u64_t length;
    if (!scratch || !size || !cnor_fs_vfs_size(file, &length) || !length || length > capacity ||
        !cnor_fs_vfs_seek(file, 0))
    {
        return CNOR_INVALID;
    }
    lh_usize_t read = 0;
    while (read < (lh_usize_t)length)
    {
        lh_usize_t actual;
        if (!cnor_fs_vfs_read(file, scratch + read, (lh_usize_t)length - read, &actual) ||
            !actual || actual > (lh_usize_t)length - read)
        {
            return CNOR_LOAD_FAILED;
        }
        read += actual;
    }
    *size = read;
    return CNOR_OK;
}
