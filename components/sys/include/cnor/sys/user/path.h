/**
 * @file
 * @brief Compare a path from a process with a permitted directory.
 */
#ifndef CNOR_SYS_USER_PATH_H
#define CNOR_SYS_USER_PATH_H

#include "lh/core/bool.h"

/**
 * @brief Check whether a path starts with a directory and continues below it.
 * @param[in] directory Terminated canonical absolute path of the directory.
 * @param[in] path Terminated path of any content; it is only compared, not validated.
 * @return true for a longer path with the directory as its complete first names,
 * false for the directory itself.
 */
lh_bool_t
cnor_sys_user_path_below(const char *directory, const char *path);

#endif /* CNOR_SYS_USER_PATH_H */
