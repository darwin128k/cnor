/**
 * @file
 * @brief Canonical relative path validation shared by VFS and filesystem providers.
 */
#ifndef CNOR_FS_PATH_H
#define CNOR_FS_PATH_H

#include "cnor/types/boolean.h"

/**
 * @brief Validate a terminated mount-relative path.
 * Rejects leading/trailing slash, empty components, dot/dot-dot and controls.
 * @param[in] path Readable terminated path.
 * @return true for a nonempty canonical relative path.
 */
cnor_bool_t
cnor_fs_path_valid(const char *path);

#endif /* CNOR_FS_PATH_H */
