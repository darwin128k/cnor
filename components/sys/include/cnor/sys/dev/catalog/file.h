/**
 * @file
 * @brief Optional VFS source adapter for the device driver catalog.
 */
#ifndef CNOR_SYS_DEV_CATALOG_FILE_H
#define CNOR_SYS_DEV_CATALOG_FILE_H

#include "cnor/device/catalog/source.h"
#include "cnor/fs/vfs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Stable caller-owned file source, initially zero except for vfs.
 * Failed closes leave a tracked file for cnor_sys_dev_catalog_file_close.
 */
struct cnor_sys_dev_catalog_file
{
    /**
     * @brief Borrowed initialized VFS namespace.
     */
    cnor_fs_vfs_t *vfs;
    /**
     * @brief Private tracked file, retained only for retryable cleanup.
     */
    cnor_fs_vfs_file_t file;
};
/**
 * @brief Alias for one VFS source.
 */
typedef struct cnor_sys_dev_catalog_file cnor_sys_dev_catalog_file_t;

/**
 * @brief Read and close a canonical absolute file before allowing driver activation.
 * @param[in,out] context Stable cnor_sys_dev_catalog_file_t source state.
 * @param[in] locator Trusted absolute VFS path.
 * @param[out] bytes Exclusive disjoint buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Exact file length, unchanged on failure.
 * @return true only after full read and successful close.
 */
lh_bool_t
cnor_sys_dev_catalog_file_read(void *context, const char *locator, lh_u8_t *bytes,
                               lh_usize_t capacity, lh_usize_t *size);

/**
 * @brief Retry pending source close before releasing the source or its mount.
 * @param[in,out] source Stable initialized VFS source.
 * @return true when no tracked file remains.
 */
lh_bool_t
cnor_sys_dev_catalog_file_close(cnor_sys_dev_catalog_file_t *source);

#endif /* CNOR_SYS_DEV_CATALOG_FILE_H */
