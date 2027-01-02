/**
 * @file
 * @brief Validate complete reads from interchangeable image providers.
 */
#include "cnor/load/source.h"

lh_bool_t
cnor_load_source_read(const cnor_load_source_t *source, const char *locator, lh_u8_t *bytes,
                      lh_usize_t capacity, lh_usize_t *size)
{
    if (!source || !source->read || !locator || !*locator || !bytes || !capacity || !size)
    {
        return lh_bool_false;
    }
    lh_usize_t length = 0;
    if (!source->read(source->context, locator, bytes, capacity, &length) || !length ||
        length > capacity)
    {
        return lh_bool_false;
    }
    *size = length;
    return lh_bool_true;
}
