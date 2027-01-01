/**
 * @file
 * @brief The string functions of the tests, made of the memory functions of LH.
 *
 * Those of LH return the end of the written bytes, not their beginning as here.
 */
#include <string.h>
#include "lh/core/memory/std.h"
#include "lh/core/null.h"

void *
memcpy(void *target, const void *source, size_t size)
{
    if (size)
    {
        (void)lh_memory_std_copy(target, (lh_ptr)source, size);
    }
    return target;
}

void *
memmove(void *target, const void *source, size_t size)
{
    if (size)
    {
        (void)lh_memory_std_move(target, (lh_ptr)source, size);
    }
    return target;
}

void *
memset(void *target, int value, size_t size)
{
    if (size)
    {
        (void)lh_memory_std_set(target, (lh_byte_t)value, size);
    }
    return target;
}

int
memcmp(const void *left, const void *right, size_t size)
{
    const unsigned char *first = left, *second = right;
    const unsigned char *found = size ? lh_memory_std_compare(left, right, size) : lh_null;
    return found ? (int)*found - (int)second[found - first] : 0;
}

size_t
strlen(const char *text)
{
    size_t size = 0;
    while (text[size])
    {
        ++size;
    }
    return size;
}

char *
strcpy(char *target, const char *source)
{
    return memcpy(target, source, strlen(source) + 1u);
}

int
strcmp(const char *left, const char *right)
{
    /* The terminator of the left text ends the comparison of a longer right one. */
    return strncmp(left, right, strlen(left) + 1u);
}

int
strncmp(const char *left, const char *right, size_t size)
{
    for (size_t i = 0; i < size; ++i)
    {
        int difference = (int)(unsigned char)left[i] - (int)(unsigned char)right[i];
        if (difference || !left[i])
        {
            return difference;
        }
    }
    return 0;
}

char *
strstr(const char *text, const char *part)
{
    size_t size = strlen(part);
    for (;; ++text)
    {
        if (!strncmp(text, part, size))
        {
            return (char *)text;
        }
        if (!*text)
        {
            return lh_null;
        }
    }
}
