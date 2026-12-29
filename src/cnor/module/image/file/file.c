/**
 * @file
 * @brief Bounded complete file read before privileged module image staging.
 */
#include "cnor/module/image/file.h"

cnor_status_t
cnor_module_image_load_file(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                            cnor_vfs_file_t *file, uint8_t *scratch, size_t capacity,
                            const cnor_module_image_backend_t *backend, void *context)
{
    return cnor_module_image_load_file_bound(image, runtime, file, scratch, capacity, backend,
                                             context, NULL);
}

cnor_status_t
cnor_module_image_load_file_bound(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                                  cnor_vfs_file_t *file, uint8_t *scratch, size_t capacity,
                                  const cnor_module_image_backend_t *backend, void *context,
                                  const cnor_module_bindings_t *bindings)
{
    uint64_t length;
    if (!image || !runtime || !scratch || !backend || !cnor_vfs_size(file, &length) || !length ||
        length > capacity || !cnor_vfs_seek(file, 0))
    {
        return CNOR_INVALID;
    }
    size_t read = 0;
    while (read < (size_t)length)
    {
        size_t actual;
        if (!cnor_vfs_read(file, scratch + read, (size_t)length - read, &actual) || !actual)
        {
            return CNOR_LOAD_FAILED;
        }
        read += actual;
    }
    return cnor_module_image_load_bound(image, runtime, scratch, (size_t)length, backend, context,
                                        bindings);
}
