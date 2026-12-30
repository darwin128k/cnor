/**
 * @file
 * @brief Read complete VFS driver images without retaining their mounts after success.
 */
#include "cnor/device/catalog/file.h"
#include "cnor/module/image/file/read.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

bool
cnor_device_catalog_file_close(cnor_device_catalog_file_t *source)
{
    return source && (!source->file.mount || cnor_vfs_close(&source->file));
}

bool
cnor_device_catalog_file_read(void *context, const char *locator, uint8_t *bytes, size_t capacity,
                              size_t *size)
{
    cnor_device_catalog_file_t *source = context;
    if (!source || !source->vfs || !size || !cnor_device_catalog_file_close(source) ||
        !cnor_vfs_open(source->vfs, locator, CNOR_FS_READ, &source->file))
    {
        return false;
    }
    size_t length;
    cnor_status_t status = cnor_module_image_read_file(&source->file, bytes, capacity, &length);
    if (!cnor_device_catalog_file_close(source) || status != CNOR_OK)
    {
        return false;
    }
    *size = length;
    return true;
}
