/**
 * @file
 * @brief Validate byte subranges before forming pointers.
 */
#include "cnor/types/null.h"
#include "cnor/memory/view.h"
#include "cnor/math.h"

const cnor_uint8_t *
cnor_memory_view_read(const void *data, cnor_size_t extent, cnor_size_t offset, cnor_size_t size)
{
    return data && cnor_math_range_size(extent, offset, size) ? (const cnor_uint8_t *)data + offset
                                                              : CNOR_NULL;
}

cnor_uint8_t *
cnor_memory_view_write(void *data, cnor_size_t extent, cnor_size_t offset, cnor_size_t size)
{
    return data && cnor_math_range_size(extent, offset, size) ? (cnor_uint8_t *)data + offset
                                                              : CNOR_NULL;
}
