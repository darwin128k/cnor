/**
 * @file
 * @brief Native filesystem file-creation callback.
 */
#ifndef CNOR_FS_CREATE_H
#define CNOR_FS_CREATE_H

#include "lh/core/bool.h"

/**
 * @brief Create one empty regular file in an existing directory.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] path Canonical relative path that does not exist yet.
 * @return true once the empty file is stored; false if the name is taken or not
 * representable, if there is no room, or on an I/O failure.
 */
typedef lh_bool_t (*cnor_fs_create_fn_t)(void *context, const char *path);

#endif /* CNOR_FS_CREATE_H */
