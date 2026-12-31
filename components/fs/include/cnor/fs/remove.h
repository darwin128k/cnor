/**
 * @file
 * @brief Native filesystem removal callback.
 */
#ifndef CNOR_FS_REMOVE_H
#define CNOR_FS_REMOVE_H

#include "lh/core/bool.h"

/**
 * @brief Remove one regular file or one empty directory.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] path Canonical relative path of an existing entry.
 * @return true once the entry is gone; false if it is open, protected or a directory
 * with entries, or on an I/O failure.
 */
typedef lh_bool_t (*cnor_fs_remove_fn_t)(void *context, const char *path);

#endif /* CNOR_FS_REMOVE_H */
