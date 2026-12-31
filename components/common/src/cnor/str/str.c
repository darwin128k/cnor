/**
 * @file
 * @brief Text comparison and bounded termination without a hosted library.
 */
#include "cnor/str.h"

lh_bool_t
cnor_str_equal(const char *left, const char *right)
{
    if (!left || !right || !*left || !*right)
    {
        return lh_bool_false;
    }
    while (*left && *left == *right)
    {
        ++left;
        ++right;
    }
    return *left == *right;
}

lh_usize_t
cnor_str_terminated(const void *data, lh_usize_t capacity)
{
    const unsigned char *bytes = data;
    if (!bytes)
    {
        return 0;
    }
    for (lh_usize_t i = 0; i < capacity; ++i)
    {
        if (!bytes[i])
        {
            return i + 1u;
        }
    }
    return 0;
}
