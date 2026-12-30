/**
 * @file
 * @brief Bounded complete image read, independent of the authentication policy.
 */
#include "cnor/module/image/file/read.h"
#include <stdint.h>
#include <stddef.h>

cnor_status_t
cnor_module_image_read_file(cnor_vfs_file_t *file, uint8_t *scratch, size_t capacity, size_t *size)
{
    uint64_t length;
    if (!scratch || !size || !cnor_vfs_size(file, &length) || !length || length > capacity ||
        !cnor_vfs_seek(file, 0))
    {
        return CNOR_INVALID;
    }
    size_t read = 0;
    while (read < (size_t)length)
    {
        size_t actual;
        if (!cnor_vfs_read(file, scratch + read, (size_t)length - read, &actual) || !actual ||
            actual > (size_t)length - read)
        {
            return CNOR_LOAD_FAILED;
        }
        read += actual;
    }
    *size = read;
    return CNOR_OK;
}
