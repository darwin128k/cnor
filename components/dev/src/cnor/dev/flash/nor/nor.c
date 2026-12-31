/**
 * @file
 * @brief Bounded read-only access to a NOR provider.
 */
#include "cnor/dev/flash/nor.h"

lh_bool_t
cnor_dev_flash_nor_read(const cnor_dev_flash_nor_t *nor, lh_uint64_t offset, lh_uint8_t *data,
                        lh_size_t size)
{
    if (!nor || !nor->capacity || !nor->read || offset > nor->capacity ||
        size > nor->capacity - offset || (size && !data))
    {
        return LH_FALSE;
    }
    return !size || nor->read(nor->context, offset, data, size);
}
