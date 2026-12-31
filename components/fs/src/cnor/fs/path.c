/**
 * @file
 * @brief Canonical relative path validation without allocations.
 */
#include "cnor/fs/path.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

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
        return LH_FALSE;
    }
    const char *component = path;
    lh_size_t length = 0;
    for (;; ++path)
    {
        unsigned char character = (unsigned char)*path;
        if (!character || character == '/')
        {
            if (!length || (length == 1u && component[0] == '.') ||
                (length == 2u && component[0] == '.' && component[1] == '.'))
            {
                return LH_FALSE;
            }
            if (!character)
            {
                return LH_TRUE;
            }
            component = path + 1;
            length = 0;
        }
        else
        {
            if (character < ' ' || character == CNOR_FS_PATH_DELETE || character == '\\')
            {
                return LH_FALSE;
            }
            ++length;
        }
    }
}
