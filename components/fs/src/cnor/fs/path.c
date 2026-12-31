/**
 * @file
 * @brief Canonical relative path validation without allocations.
 */
#include "cnor/fs/path.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief ASCII delete control byte, not valid in canonical paths.
 */
#ifndef CNOR_FS_PATH_DELETE
#    define CNOR_FS_PATH_DELETE 127u
#endif /* CNOR_FS_PATH_DELETE */

lh_bool_t
cnor_fs_path_valid(const char *path)
{
    if (!path || !*path)
    {
        return lh_bool_false;
    }
    const char *component = path;
    lh_usize_t length = 0;
    for (;; ++path)
    {
        unsigned char character = (unsigned char)*path;
        if (!character || character == '/')
        {
            if (!length || (length == 1u && component[0] == '.') ||
                (length == 2u && component[0] == '.' && component[1] == '.'))
            {
                return lh_bool_false;
            }
            if (!character)
            {
                return lh_bool_true;
            }
            component = path + 1;
            length = 0;
        }
        else
        {
            if (character < ' ' || character == CNOR_FS_PATH_DELETE || character == '\\')
            {
                return lh_bool_false;
            }
            ++length;
        }
    }
}
