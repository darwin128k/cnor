/**
 * @file
 * @brief Canonical relative path validation without allocations.
 */
#include "cnor/fs/path.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief ASCII delete control byte, not valid in canonical paths.
 */
#ifndef CNOR_FS_PATH_DELETE
#    define CNOR_FS_PATH_DELETE 127u

#endif /* CNOR_FS_PATH_DELETE */

cnor_bool_t
cnor_fs_path_valid(const char *path)
{
    if (!path || !*path)
    {
        return CNOR_FALSE;
    }
    const char *component = path;
    cnor_size_t length = 0;
    for (;; ++path)
    {
        unsigned char character = (unsigned char)*path;
        if (!character || character == '/')
        {
            if (!length || (length == 1u && component[0] == '.') ||
                (length == 2u && component[0] == '.' && component[1] == '.'))
            {
                return CNOR_FALSE;
            }
            if (!character)
            {
                return CNOR_TRUE;
            }
            component = path + 1;
            length = 0;
        }
        else
        {
            if (character < ' ' || character == CNOR_FS_PATH_DELETE || character == '\\')
            {
                return CNOR_FALSE;
            }
            ++length;
        }
    }
}
