/**
 * @file
 * @brief Text comparison and bounded termination without a hosted library.
 */
#include "lh/text.h"

lh_bool_t
lh_text_equal(const char *left, const char *right)
{
    if (!left || !right || !*left || !*right)
    {
        return LH_FALSE;
    }
    while (*left && *left == *right)
    {
        ++left;
        ++right;
    }
    return *left == *right;
}

lh_size_t
lh_text_terminated(const void *data, lh_size_t capacity)
{
    const unsigned char *bytes = data;
    if (!bytes)
    {
        return 0;
    }
    for (lh_size_t i = 0; i < capacity; ++i)
    {
        if (!bytes[i])
        {
            return i + 1u;
        }
    }
    return 0;
}
