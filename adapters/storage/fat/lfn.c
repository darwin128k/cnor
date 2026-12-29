/**
 * @file
 * @brief Validate VFAT sequence structure before matching a long filename.
 */
#include "adapters/storage/fat/lfn.h"
#include "adapters/storage/fat/layout.h"

/**
 * @brief Alias checksum rotation by one bit.
 * @param[in] entry Following short directory record.
 * @return Eight-bit checksum over the eleven alias bytes.
 */
static uint8_t
checksum(const uint8_t *entry)
{
    uint8_t result = 0;
    for (size_t i = 0; i < CNOR_FAT_NAME_BYTES; ++i)
    {
        result =
            (uint8_t)((result >> 1u) + ((result & 1u) << (CNOR_FAT_BYTE_SHIFT - 1u)) + entry[i]);
    }
    return result;
}

void
cnor_fat_lfn_reset(cnor_fat_lfn_t *state)
{
    state->valid = false;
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
fragment(uint16_t *units, const uint8_t *bytes, size_t count)
{
    for (size_t i = 0; i < count; ++i)
    {
        units[i] = cnor_fat_word(bytes + i * sizeof(uint16_t));
    }
}

void
cnor_fat_lfn_add(cnor_fat_lfn_t *state, const uint8_t *entry)
{
    uint8_t raw = entry[0];
    uint8_t ord = raw & CNOR_FAT_LFN_ORD_MASK;
    if (!ord || ord > CNOR_FAT_LFN_RECORDS || (raw & CNOR_FAT_LFN_ORD_RESERVED) ||
        entry[CNOR_FAT_LFN_TYPE_OFFSET] || cnor_fat_word(entry + CNOR_FAT_LOW_OFFSET))
    {
        cnor_fat_lfn_reset(state);
        return;
    }
    if (raw & CNOR_FAT_LFN_LAST)
    {
        state->valid = true;
        state->remaining = ord;
        state->capacity = (size_t)ord * CNOR_FAT_LFN_UNITS;
        state->checksum = entry[CNOR_FAT_LFN_CHECKSUM_OFFSET];
    }
    if (!state->valid || ord != state->remaining ||
        entry[CNOR_FAT_LFN_CHECKSUM_OFFSET] != state->checksum)
    {
        cnor_fat_lfn_reset(state);
        return;
    }
    uint16_t *units = state->units + (size_t)(ord - 1u) * CNOR_FAT_LFN_UNITS;
    fragment(units, entry + CNOR_FAT_LFN_NAME1, CNOR_FAT_LFN_NAME1_UNITS);
    units += CNOR_FAT_LFN_NAME1_UNITS;
    fragment(units, entry + CNOR_FAT_LFN_NAME2, CNOR_FAT_LFN_NAME2_UNITS);
    units += CNOR_FAT_LFN_NAME2_UNITS;
    fragment(units, entry + CNOR_FAT_LFN_NAME3, CNOR_FAT_LFN_NAME3_UNITS);
    --state->remaining;
}

bool
cnor_fat_lfn_matches(const cnor_fat_lfn_t *state, const uint8_t *entry, const cnor_fat_name_t *name)
{
    if (!state->valid || state->remaining || checksum(entry) != state->checksum ||
        name->count > state->capacity || name->count <= state->capacity - CNOR_FAT_LFN_UNITS)
    {
        return false;
    }
    for (size_t i = 0; i < name->count; ++i)
    {
        if (cnor_fat_fold(state->units[i]) != name->units[i])
        {
            return false;
        }
    }
    if (name->count == state->capacity)
    {
        return true;
    }
    if (state->units[name->count])
    {
        return false;
    }
    for (size_t i = name->count + 1u; i < state->capacity; ++i)
    {
        if (state->units[i] != CNOR_FAT_LFN_FILL)
        {
            return false;
        }
    }
    return true;
}
