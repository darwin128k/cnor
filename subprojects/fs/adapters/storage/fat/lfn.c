/**
 * @file
 * @brief Validate VFAT sequence structure before matching a long filename.
 */
#include "adapters/storage/fat/lfn.h"
#include "adapters/storage/fat/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_uint8_t
cnor_fat_lfn_checksum(const cnor_uint8_t *entry)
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
    /* Only the low cluster word is reserved in a long-name record; the high
       word and the timestamps carry name characters there. */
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

/**
 * @brief Validate one complete sequence and measure its name length.
 * @param[in] state Complete long-name sequence.
 * @param[in] entry Following live short directory record.
 * @param[out] length Writable name length in UTF-16 units, unchanged on failure.
 * @return true for a complete sequence with an agreeing checksum and valid padding.
 */
static cnor_bool_t
measured(const cnor_fat_lfn_t *state, const cnor_uint8_t *entry, cnor_size_t *length)
{
    if (!state || !entry || !length || !state->valid || state->remaining ||
        cnor_fat_lfn_checksum(entry) != state->checksum)
    {
        return CNOR_FALSE;
    }
    cnor_size_t used = 0;
    while (used < state->capacity && state->units[used])
    {
        ++used;
    }
    if (used == state->capacity)
    {
        /* A name without a terminator must fill whole records. */
        if (state->capacity > CNOR_FAT_LFN_MAX ||
            state->capacity % CNOR_FAT_LFN_UNITS != 0u)
        {
            return CNOR_FALSE;
        }
    }
    else
    {
        /* The terminator must stay inside the last record of the sequence. */
        if (used < state->capacity - CNOR_FAT_LFN_UNITS)
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t i = used + 1u; i < state->capacity; ++i)
        {
            if (state->units[i] != CNOR_FAT_LFN_FILL)
            {
                return CNOR_FALSE;
            }
        }
    }
    if (used > CNOR_FAT_LFN_MAX)
    {
        return CNOR_FALSE;
    }
    *length = used;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fat_lfn_length(const cnor_fat_lfn_t *state, const cnor_uint8_t *entry, cnor_size_t *length)
{
    return measured(state, entry, length);
}

cnor_bool_t
cnor_fat_lfn_extract(const cnor_fat_lfn_t *state, const cnor_uint8_t *entry, cnor_uint16_t *units,
                     cnor_size_t capacity, cnor_size_t *count)
{
    cnor_size_t length = 0;
    if (!units || !count || !measured(state, entry, &length) || length > capacity)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < length; ++i)
    {
        units[i] = state->units[i];
    }
    *count = length;
    return CNOR_TRUE;
}

/**
 * @brief Compare validated name units with a folded requested component.
 * @param[in] units Name units in logical order.
 * @param[in] count Number of name units.
 * @param[in] name Validated requested component with folded units.
 * @return true only on an exact folded name of the same length.
 */
static cnor_bool_t
same_name(const cnor_uint16_t *units, cnor_size_t count, const cnor_fat_name_t *name)
{
    if (!units || !name || count != name->count)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        if (cnor_fat_fold(units[i]) != name->units[i])
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fat_lfn_matches(const cnor_fat_lfn_t *state, const cnor_uint8_t *entry,
                     const cnor_fat_name_t *name)
{
    cnor_uint16_t units[CNOR_FAT_LFN_MAX];
    cnor_size_t count = 0;
    if (!name || !cnor_fat_lfn_extract(state, entry, units, CNOR_FAT_LFN_MAX, &count))
    {
        return CNOR_FALSE;
    }
    return same_name(units, count, name);
}
