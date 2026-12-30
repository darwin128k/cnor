/**
 * @file
 * @brief Validate VFAT sequence structure before matching a long filename.
 */
#include "adapters/storage/fat/lfn.h"
#include "adapters/storage/fat/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Alias checksum rotation by one bit.
 * @param[in] entry Following short directory record.
 * @return Eight-bit checksum over the eleven alias bytes.
 */
static cnor_uint8_t
checksum(const cnor_uint8_t *entry)
{
    cnor_uint8_t result = 0;
    for (cnor_size_t i = 0; i < CNOR_FAT_NAME_BYTES; ++i)
    {
        result = (cnor_uint8_t)((result >> 1u) + ((result & 1u) << (CNOR_FAT_BYTE_SHIFT - 1u)) +
                                entry[i]);
    }
    return result;
}

void
cnor_fat_lfn_reset(cnor_fat_lfn_t *state)
{
    state->valid = CNOR_FALSE;
    state->capacity = 0;
    state->remaining = 0;
    state->checksum = 0;
}

/**
 * @brief Copy one packed UTF-16 fragment into its logical sequence position.
 * @param[out] units Destination unit range.
 * @param[in] bytes Source fragment.
 * @param[in] count Number of complete UTF-16 units.
 */
static void
fragment(cnor_uint16_t *units, const cnor_uint8_t *bytes, cnor_size_t count)
{
    for (cnor_size_t i = 0; i < count; ++i)
    {
        units[i] = cnor_fat_word(bytes + i * sizeof(cnor_uint16_t));
    }
}

void
cnor_fat_lfn_add(cnor_fat_lfn_t *state, const cnor_uint8_t *entry)
{
    cnor_uint8_t raw = entry[0];
    cnor_uint8_t ord = raw & CNOR_FAT_LFN_ORD_MASK;
    if (!ord || ord > CNOR_FAT_LFN_RECORDS || (raw & CNOR_FAT_LFN_ORD_RESERVED) ||
        entry[CNOR_FAT_LFN_TYPE_OFFSET] || cnor_fat_word(entry + CNOR_FAT_LOW_OFFSET))
    {
        cnor_fat_lfn_reset(state);
        return;
    }
    if (raw & CNOR_FAT_LFN_LAST)
    {
        state->valid = CNOR_TRUE;
        state->remaining = ord;
        state->capacity = (cnor_size_t)ord * CNOR_FAT_LFN_UNITS;
        state->checksum = entry[CNOR_FAT_LFN_CHECKSUM_OFFSET];
    }
    if (!state->valid || ord != state->remaining ||
        entry[CNOR_FAT_LFN_CHECKSUM_OFFSET] != state->checksum)
    {
        cnor_fat_lfn_reset(state);
        return;
    }
    cnor_uint16_t *units = state->units + (cnor_size_t)(ord - 1u) * CNOR_FAT_LFN_UNITS;
    fragment(units, entry + CNOR_FAT_LFN_NAME1, CNOR_FAT_LFN_NAME1_UNITS);
    units += CNOR_FAT_LFN_NAME1_UNITS;
    fragment(units, entry + CNOR_FAT_LFN_NAME2, CNOR_FAT_LFN_NAME2_UNITS);
    units += CNOR_FAT_LFN_NAME2_UNITS;
    fragment(units, entry + CNOR_FAT_LFN_NAME3, CNOR_FAT_LFN_NAME3_UNITS);
    --state->remaining;
}

cnor_bool_t
cnor_fat_lfn_matches(const cnor_fat_lfn_t *state, const cnor_uint8_t *entry,
                     const cnor_fat_name_t *name)
{
    if (!state->valid || state->remaining || checksum(entry) != state->checksum ||
        name->count > state->capacity || name->count <= state->capacity - CNOR_FAT_LFN_UNITS)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < name->count; ++i)
    {
        if (cnor_fat_fold(state->units[i]) != name->units[i])
        {
            return CNOR_FALSE;
        }
    }
    if (name->count == state->capacity)
    {
        return CNOR_TRUE;
    }
    if (state->units[name->count])
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = name->count + 1u; i < state->capacity; ++i)
    {
        if (state->units[i] != CNOR_FAT_LFN_FILL)
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}
