/**
 * @file
 * @brief Authenticate bounded VFS file bytes through the independent signed loader.
 */
#include "cnor/module/image/signed/file.h"
#include "cnor/module/image/file/read.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

cnor_status_t
cnor_module_image_load_signed_file(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                                   cnor_vfs_file_t *file, cnor_uint8_t *scratch,
                                   cnor_size_t capacity, const cnor_module_image_backend_t *backend,
                                   void *context, const cnor_module_bindings_t *bindings,
                                   const cnor_module_verifier_t *verifier)
{
    if (!image || !runtime || !backend || !verifier || !verifier->verify)
    {
        return CNOR_INVALID;
    }
    cnor_size_t length;
    cnor_status_t status = cnor_module_image_read_file(file, scratch, capacity, &length);
    return status == CNOR_OK ? cnor_module_image_load_signed(image, runtime, scratch, length,
                                                             backend, context, bindings, verifier)
                             : status;
}
