/**
 * @file
 * @brief Bounded complete image read, independent of the authentication policy.
 */
#include "cnor/sys/module/image/file/read.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

cnor_status_t
cnor_sys_module_image_read_file(cnor_fs_vfs_file_t *file, lh_uint8_t *scratch, lh_size_t capacity,
                                lh_size_t *size)
{
    lh_uint64_t length;
    if (!scratch || !size || !cnor_fs_vfs_size(file, &length) || !length || length > capacity ||
        !cnor_fs_vfs_seek(file, 0))
    {
        return CNOR_INVALID;
    }
    lh_size_t read = 0;
    while (read < (lh_size_t)length)
    {
        lh_size_t actual;
        if (!cnor_fs_vfs_read(file, scratch + read, (lh_size_t)length - read, &actual) || !actual ||
            actual > (lh_size_t)length - read)
        {
            return CNOR_LOAD_FAILED;
        }
        read += actual;
    }
    *size = read;
    return CNOR_OK;
}
