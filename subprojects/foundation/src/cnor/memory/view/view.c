/**
 * @file
 * @brief Validate byte subranges before forming pointers.
 */
#include "cnor/memory/view.h"
#include "cnor/math.h"

const uint8_t *
cnor_memory_view_read(const void *data, size_t extent, size_t offset, size_t size)
{
    return data && cnor_math_range_size(extent, offset, size) ? (const uint8_t *)data + offset
                                                              : NULL;
}

uint8_t *
cnor_memory_view_write(void *data, size_t extent, size_t offset, size_t size)
{
    return data && cnor_math_range_size(extent, offset, size) ? (uint8_t *)data + offset : NULL;
}
