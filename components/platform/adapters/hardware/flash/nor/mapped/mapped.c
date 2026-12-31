/**
 * @file
 * @brief Volatile byte reads from an already mapped NOR array.
 */
#include "lh/address/limits.h"
#include "adapters/hardware/flash/nor/mapped/mapped.h"

/**
 * @brief Read a validated mapping interval without changing array state.
 * @param[in,out] context Stable mapped NOR state.
 * @param[in] offset Byte offset.
 * @param[out] data Writable disjoint destination.
 * @param[in] size Requested byte count.
 * @return true on transfer, false on invalid extent.
 */
static lh_bool_t
cnor_flash_nor_mapped_read_array(void *context, lh_uint64_t offset, lh_uint8_t *data,
                                 lh_size_t size)
{
    cnor_flash_nor_mapped_t *mapped = context;
    if (!mapped || !mapped->base || !mapped->length ||
        mapped->length - 1u > LH_UINTPTR_MAX - mapped->base || offset > mapped->length ||
        size > mapped->length - offset || (size && !data))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < size; ++i)
    {
        data[i] = *(const volatile lh_uint8_t *)(mapped->base + (lh_uintptr_t)offset + i);
    }
    return LH_TRUE;
}

lh_bool_t
cnor_flash_nor_mapped_init(cnor_flash_nor_mapped_t *mapped, lh_uintptr_t base, lh_size_t length)
{
    if (!mapped || !base || !length || length - 1u > LH_UINTPTR_MAX - base)
    {
        return LH_FALSE;
    }
    mapped->base = base;
    mapped->length = length;
    mapped->nor.capacity = length;
    mapped->nor.read = cnor_flash_nor_mapped_read_array;
    mapped->nor.context = mapped;
    return LH_TRUE;
}
