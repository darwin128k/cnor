/**
 * @file
 * @brief Exact nonempty text comparison without a hosted library.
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
