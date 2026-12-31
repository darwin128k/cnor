/**
 * @file
 * @brief Complete bounded VFS image read shared by trusted and authenticated loaders.
 */
#ifndef CNOR_SYS_MODULE_IMAGE_FILE_READ_H
#define CNOR_SYS_MODULE_IMAGE_FILE_READ_H

#include "cnor/module/status.h"
#include "cnor/fs/vfs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Read an entire nonempty file into exclusive caller-owned storage.
 * The source is not retained and a partial read never reaches native staging.
 * @param[in,out] file Live readable source file.
 * @param[out] scratch Writable disjoint buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Exact bytes read, unchanged on failure.
 * @return CNOR_OK after a complete bounded read.
 */
cnor_status_t
cnor_sys_module_image_read_file(cnor_fs_vfs_file_t *file, lh_u8_t *scratch, lh_usize_t capacity,
                                lh_usize_t *size);

#endif /* CNOR_SYS_MODULE_IMAGE_FILE_READ_H */
