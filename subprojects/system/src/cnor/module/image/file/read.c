/**
 * @file
 * @brief Bounded complete image read, independent of the authentication policy.
 */
#include "cnor/module/image/file/read.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

cnor_status_t
cnor_module_image_read_file(cnor_vfs_file_t *file, cnor_uint8_t *scratch, cnor_size_t capacity,
                            cnor_size_t *size)
{
    cnor_uint64_t length;
    if (!scratch || !size || !cnor_vfs_size(file, &length) || !length || length > capacity ||
        !cnor_vfs_seek(file, 0))
    {
        return CNOR_INVALID;
    }
    cnor_size_t read = 0;
    while (read < (cnor_size_t)length)
    {
        cnor_size_t actual;
        if (!cnor_vfs_read(file, scratch + read, (cnor_size_t)length - read, &actual) || !actual ||
            actual > (cnor_size_t)length - read)
        {
            return CNOR_LOAD_FAILED;
        }
        read += actual;
    }
    *size = read;
    return CNOR_OK;
}
