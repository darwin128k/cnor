/**
 * @file
 * @brief Bounded read-only access to a NOR provider.
 */
#include "cnor/dev/flash/nor.h"

lh_bool_t
cnor_dev_flash_nor_read(const cnor_dev_flash_nor_t *nor, lh_u64_t offset, lh_u8_t *data,
                        lh_usize_t size)
{
    if (!nor || !nor->capacity || !nor->read || offset > nor->capacity ||
        size > nor->capacity - offset || (size && !data))
    {
        return lh_bool_false;
    }
    return !size || nor->read(nor->context, offset, data, size);
}
