/**
 * @file
 * @brief Native filesystem open callback.
 */
#ifndef CNOR_FS_OPEN_H
#define CNOR_FS_OPEN_H

#include "cnor/fs/mode.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Open one validated mount-relative path.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] path Nonempty canonical relative path.
 * @param[in] mode Requested access.
 * @param[out] file Writable nonzero native cookie; unchanged on failure.
 * @return true on successful open.
 */
typedef cnor_bool_t (*cnor_fs_open_fn_t)(void *context, const char *path, cnor_fs_mode_t mode,
                                         cnor_uint32_t *file);

#endif /* CNOR_FS_OPEN_H */
