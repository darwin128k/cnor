/**
 * @file
 * @brief Optional VFS adapter for the fail-closed authenticated native loader.
 */
#ifndef CNOR_SYS_MODULE_IMAGE_SIGNED_FILE_H
#define CNOR_SYS_MODULE_IMAGE_SIGNED_FILE_H

#include "cnor/module/image/signed.h"
#include "cnor/fs/vfs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Read and authenticate a complete file before native executable staging.
 * The caller retains the file and scratch ownership; the source mount can be
 * released after loading without affecting the active module.
 * @param[in,out] image Stable detached module state.
 * @param[in,out] runtime Initialized serialized runtime namespace.
 * @param[in,out] file Live readable source file.
 * @param[out] scratch Exclusive disjoint image buffer.
 * @param[in] capacity Buffer capacity in bytes.
 * @param[in] backend Trusted exclusive code backend.
 * @param[in,out] context Trusted module callback context.
 * @param[in,out] bindings Trusted binding plan or null for unbound image.
 * @param[in] verifier Required trust policy.
 * @return Explicit read, authentication or lifecycle result.
 */
cnor_status_t
cnor_sys_module_image_load_signed_file(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                                       cnor_fs_vfs_file_t *file, lh_u8_t *scratch,
                                       lh_usize_t capacity,
                                       const cnor_module_image_backend_t *backend, void *context,
                                       const cnor_module_bindings_t *bindings,
                                       const cnor_module_verifier_t *verifier);

#endif /* CNOR_SYS_MODULE_IMAGE_SIGNED_FILE_H */
