/**
 * @file
 * @brief Compare a path with a directory name by name.
 */
#include "cnor/sys/user/path.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_sys_user_path_below(const char *directory, const char *path)
{
    while (*directory && *directory == *path)
    {
        ++directory;
        ++path;
    }
    return !*directory && *path == '/';
}
