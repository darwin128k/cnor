/**
 * @file
 * @brief Text comparison and bounded termination without a hosted library.
 */
#include "cnor/text.h"

bool
cnor_text_equal(const char *left, const char *right)
{
    if (!left || !right || !*left || !*right)
    {
        return false;
    }
    while (*left && *left == *right)
    {
        ++left;
        ++right;
    }
    return *left == *right;
}

size_t
cnor_text_terminated(const void *data, size_t capacity)
{
    const unsigned char *bytes = data;
    if (!bytes)
    {
        return 0;
    }
    for (size_t i = 0; i < capacity; ++i)
    {
        if (!bytes[i])
        {
            return i + 1u;
        }
    }
    return 0;
}
