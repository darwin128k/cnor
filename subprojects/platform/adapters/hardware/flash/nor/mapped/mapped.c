/**
 * @file
 * @brief Volatile byte reads from an already mapped NOR array.
 */
#include "adapters/hardware/flash/nor/mapped/mapped.h"

/**
 * @brief Read a validated mapping interval without changing array state.
 * @param[in,out] context Stable mapped NOR state.
 * @param[in] offset Byte offset.
 * @param[out] data Writable disjoint destination.
 * @param[in] size Requested byte count.
 * @return true on transfer, false on invalid extent.
 */
static cnor_bool_t
cnor_flash_nor_mapped_read_array(void *context, cnor_uint64_t offset, cnor_uint8_t *data,
                                 cnor_size_t size)
{
    cnor_flash_nor_mapped_t *mapped = context;
    if (!mapped || !mapped->base || !mapped->length ||
        mapped->length - 1u > CNOR_UINTPTR_MAX - mapped->base || offset > mapped->length ||
        size > mapped->length - offset || (size && !data))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < size; ++i)
    {
        data[i] = *(const volatile cnor_uint8_t *)(mapped->base + (cnor_uintptr_t)offset + i);
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_flash_nor_mapped_init(cnor_flash_nor_mapped_t *mapped, cnor_uintptr_t base, cnor_size_t length)
{
    if (!mapped || !base || !length || length - 1u > CNOR_UINTPTR_MAX - base)
    {
        return CNOR_FALSE;
    }
    mapped->base = base;
    mapped->length = length;
    mapped->nor.capacity = length;
    mapped->nor.read = cnor_flash_nor_mapped_read_array;
    mapped->nor.context = mapped;
    return CNOR_TRUE;
}
