/**
 * @file
 * @brief Native signed-module smoke proof over a real module file.
 */
#ifndef CNOR_QEMU_MODULE_SIGN_LOAD_H
#define CNOR_QEMU_MODULE_SIGN_LOAD_H
#include "cnor/module/image/signed/file.h"

/**
 * @brief Reject tampered and unsigned images, then load the genuine signed file.
 * @param[in,out] image Stable detached loaded module state.
 * @param[in,out] runtime Initialized module namespace.
 * @param[in,out] file Live readable source file.
 * @param[out] scratch Exclusive image buffer.
 * @param[in] capacity Buffer size.
 * @param[in] backend Trusted native executable backend.
 * @param[in,out] context Trusted native callback context.
 * @param[in,out] bindings Trusted binding plan.
 * @return true only after authentication rejection tests and successful genuine load.
 */
bool
cnor_qemu_module_signed_load(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                             cnor_vfs_file_t *file, uint8_t *scratch, size_t capacity,
                             const cnor_module_image_backend_t *backend, void *context,
                             const cnor_module_bindings_t *bindings);
#endif
