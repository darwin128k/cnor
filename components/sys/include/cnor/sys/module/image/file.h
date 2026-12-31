/**
 * @file
 * @brief Optional VFS-to-native-module loader, independent of storage format.
 */
#ifndef CNOR_SYS_MODULE_IMAGE_FILE_H
#define CNOR_SYS_MODULE_IMAGE_FILE_H

#include "cnor/module/image.h"
#include "cnor/fs/vfs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Read a complete trusted module file and stage it through the image loader.
 * The caller still owns the open file and can close/unmount immediately after loading.
 * @param[in,out] image Stable fresh or released loaded module.
 * @param[in,out] runtime Initialized runtime namespace.
 * @param[in,out] file Live readable VFS file.
 * @param[out] scratch Disjoint caller-provided image buffer.
 * @param[in] capacity Scratch size in bytes.
 * @param[in] backend Exclusive code backend kept alive through unload.
 * @param[in,out] context Trusted native callback context.
 * @return Explicit load or lifecycle status.
 */
cnor_status_t
cnor_sys_module_image_load_file(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                                cnor_fs_vfs_file_t *file, lh_u8_t *scratch, lh_usize_t capacity,
                                const cnor_module_image_backend_t *backend, void *context);
/**
 * @brief Read and load a module file with a matching versioned binding plan.
 * @param[in,out] image Stable released module instance.
 * @param[in,out] runtime Initialized namespace.
 * @param[in,out] file Live readable source file.
 * @param[out] scratch Disjoint caller-owned image buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[in] backend Stable exclusive code backend.
 * @param[in,out] context Trusted callback context.
 * @param[in,out] bindings Stable binding plan, null for version one.
 * @return Explicit load or lifecycle status.
 */
cnor_status_t
cnor_sys_module_image_load_file_bound(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                                      cnor_fs_vfs_file_t *file, lh_u8_t *scratch,
                                      lh_usize_t capacity,
                                      const cnor_module_image_backend_t *backend, void *context,
                                      const cnor_module_bindings_t *bindings);

#endif /* CNOR_SYS_MODULE_IMAGE_FILE_H */
