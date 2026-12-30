/**
 * @file
 * @brief Bounded read-only access to a NOR provider.
 */
#include "cnor/flash/nor.h"

cnor_bool_t
cnor_flash_nor_read(const cnor_flash_nor_t *nor, cnor_uint64_t offset, cnor_uint8_t *data,
                    cnor_size_t size)
{
    if (!nor || !nor->capacity || !nor->read || offset > nor->capacity ||
        size > nor->capacity - offset || (size && !data))
    {
        return CNOR_FALSE;
    }
    return !size || nor->read(nor->context, offset, data, size);
}
