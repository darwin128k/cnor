/**
 * @file
 * @brief Native filesystem rename callback.
 */
#ifndef CNOR_FS_RENAME_H
#define CNOR_FS_RENAME_H

#include "lh/core/bool.h"

/**
 * @brief Give a file or a directory another name, in the same or in another directory.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] from Canonical relative path of an existing entry.
 * @param[in] to Canonical relative path that does not exist yet, in an existing directory.
 * @return true once only the new name leads to the entry; false if the entry is open or
 * protected, if a directory would move below itself, or on an I/O failure.
 */
typedef lh_bool_t (*cnor_fs_rename_fn_t)(void *context, const char *from, const char *to);

#endif /* CNOR_FS_RENAME_H */
