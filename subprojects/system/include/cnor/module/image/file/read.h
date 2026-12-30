/**
 * @file
 * @brief Complete bounded VFS image read shared by trusted and authenticated loaders.
 */
#ifndef CNOR_MODULE_IMAGE_FILE_READ_H
#define CNOR_MODULE_IMAGE_FILE_READ_H

#include "cnor/module/status.h"
#include "cnor/vfs.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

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
cnor_module_image_read_file(cnor_vfs_file_t *file, cnor_uint8_t *scratch, cnor_size_t capacity,
                            cnor_size_t *size);

#endif /* CNOR_MODULE_IMAGE_FILE_READ_H */
