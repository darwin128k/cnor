/**
 * @file
 * @brief Optional VFS source adapter for the device driver catalog.
 */
#ifndef CNOR_DEVICE_CATALOG_FILE_H
#define CNOR_DEVICE_CATALOG_FILE_H

#include "cnor/device/catalog/source.h"
#include "cnor/vfs.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Stable caller-owned file source, initially zero except for vfs.
 * Failed closes leave a tracked file for cnor_device_catalog_file_close.
 */
struct cnor_device_catalog_file
{
    /**
     * @brief Borrowed initialized VFS namespace.
     */
    cnor_vfs_t *vfs;
    /**
     * @brief Private tracked file, retained only for retryable cleanup.
     */
    cnor_vfs_file_t file;
};
/**
 * @brief Alias for one VFS source.
 */
typedef struct cnor_device_catalog_file cnor_device_catalog_file_t;

/**
 * @brief Read and close a canonical absolute file before allowing driver activation.
 * @param[in,out] context Stable cnor_device_catalog_file_t source state.
 * @param[in] locator Trusted absolute VFS path.
 * @param[out] bytes Exclusive disjoint buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Exact file length, unchanged on failure.
 * @return true only after full read and successful close.
 */
cnor_bool_t
cnor_device_catalog_file_read(void *context, const char *locator, cnor_uint8_t *bytes,
                              cnor_size_t capacity, cnor_size_t *size);

/**
 * @brief Retry pending source close before releasing the source or its mount.
 * @param[in,out] source Stable initialized VFS source.
 * @return true when no tracked file remains.
 */
cnor_bool_t
cnor_device_catalog_file_close(cnor_device_catalog_file_t *source);

#endif /* CNOR_DEVICE_CATALOG_FILE_H */
