/**
 * @file
 * @brief Read complete VFS driver images without retaining their mounts after success.
 */
#include "cnor/sys/dev/catalog/file.h"
#include "cnor/sys/module/image/file/read.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_sys_dev_catalog_file_close(cnor_sys_dev_catalog_file_t *source)
{
    return source && (!source->file.mount || cnor_fs_vfs_close(&source->file));
}

lh_bool_t
cnor_sys_dev_catalog_file_read(void *context, const char *locator, lh_uint8_t *bytes,
                               lh_size_t capacity, lh_size_t *size)
{
    cnor_sys_dev_catalog_file_t *source = context;
    if (!source || !source->vfs || !size || !cnor_sys_dev_catalog_file_close(source) ||
        !cnor_fs_vfs_open(source->vfs, locator, CNOR_FS_READ, &source->file))
    {
        return LH_FALSE;
    }
    lh_size_t length;
    cnor_status_t status = cnor_sys_module_image_read_file(&source->file, bytes, capacity, &length);
    if (!cnor_sys_dev_catalog_file_close(source) || status != CNOR_OK)
    {
        return LH_FALSE;
    }
    *size = length;
    return LH_TRUE;
}
