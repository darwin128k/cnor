/**
 * @file
 * @brief Bounded complete file read before privileged module image staging.
 */
#include "cnor/module/image/file.h"
#include "cnor/module/image/file/read.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/null.h"

cnor_status_t
cnor_module_image_load_file(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                            cnor_vfs_file_t *file, cnor_uint8_t *scratch, cnor_size_t capacity,
                            const cnor_module_image_backend_t *backend, void *context)
{
    return cnor_module_image_load_file_bound(image, runtime, file, scratch, capacity, backend,
                                             context, CNOR_NULL);
}

cnor_status_t
cnor_module_image_load_file_bound(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                                  cnor_vfs_file_t *file, cnor_uint8_t *scratch,
                                  cnor_size_t capacity, const cnor_module_image_backend_t *backend,
                                  void *context, const cnor_module_bindings_t *bindings)
{
    if (!image || !runtime || !backend)
    {
        return CNOR_INVALID;
    }
    cnor_size_t length;
    cnor_status_t status = cnor_module_image_read_file(file, scratch, capacity, &length);
    return status == CNOR_OK ? cnor_module_image_load_bound(image, runtime, scratch, length,
                                                            backend, context, bindings)
                             : status;
}
