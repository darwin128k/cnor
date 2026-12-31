/**
 * @file
 * @brief Authenticate bounded VFS file bytes through the independent signed loader.
 */
#include "cnor/sys/module/image/signed/file.h"
#include "cnor/sys/module/image/file/read.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

cnor_status_t
cnor_sys_module_image_load_signed_file(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                                       cnor_fs_vfs_file_t *file, lh_u8_t *scratch,
                                       lh_usize_t capacity,
                                       const cnor_module_image_backend_t *backend, void *context,
                                       const cnor_module_bindings_t *bindings,
                                       const cnor_module_verifier_t *verifier)
{
    if (!image || !runtime || !backend || !verifier || !verifier->verify)
    {
        return CNOR_INVALID;
    }
    lh_usize_t length;
    cnor_status_t status = cnor_sys_module_image_read_file(file, scratch, capacity, &length);
    return status == CNOR_OK ? cnor_module_image_load_signed(image, runtime, scratch, length,
                                                             backend, context, bindings, verifier)
                             : status;
}
