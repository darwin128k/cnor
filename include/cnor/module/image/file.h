/**
 * @file
 * @brief Optional VFS-to-native-module loader, independent of storage format.
 */
#ifndef CNOR_MODULE_IMAGE_FILE_H
#define CNOR_MODULE_IMAGE_FILE_H
#include "cnor/module/image.h"
#include "cnor/vfs.h"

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
cnor_module_image_load_file(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                            cnor_vfs_file_t *file, uint8_t *scratch, size_t capacity,
                            const cnor_module_image_backend_t *backend, void *context);
#endif
