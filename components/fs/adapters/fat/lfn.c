/**
 * @file
 * @brief Validate VFAT sequence structure before matching a long filename.
 */
#include "cnor/fs/fat/lfn.h"
#include "cnor/fs/fat/layout.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_uint8_t
cnor_fs_fat_lfn_checksum(const lh_uint8_t *entry)
{
    lh_uint8_t result = 0;
    for (lh_size_t i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        result = (lh_uint8_t)((result >> 1u) + ((result & 1u) << (CNOR_FS_FAT_BYTE_SHIFT - 1u)) +
                              entry[i]);
    }
    return result;
}

void
cnor_fs_fat_lfn_reset(cnor_fs_fat_lfn_t *state)
{
    state->valid = LH_FALSE;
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
fragment(lh_uint16_t *units, const lh_uint8_t *bytes, lh_size_t count)
{
    for (lh_size_t i = 0; i < count; ++i)
    {
        units[i] = cnor_fs_fat_word(bytes + i * sizeof(lh_uint16_t));
    }
}

void
cnor_fs_fat_lfn_add(cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry)
{
    lh_uint8_t raw = entry[0];
    lh_uint8_t ord = raw & CNOR_FS_FAT_LFN_ORD_MASK;
    /* Only the low cluster word is reserved in a long-name record; the high
       word and the timestamps carry name characters there. */
    if (!ord || ord > CNOR_FS_FAT_LFN_RECORDS || (raw & CNOR_FS_FAT_LFN_ORD_RESERVED) ||
        entry[CNOR_FS_FAT_LFN_TYPE_OFFSET] || cnor_fs_fat_word(entry + CNOR_FS_FAT_LOW_OFFSET))
    {
        cnor_fs_fat_lfn_reset(state);
        return;
    }
    if (raw & CNOR_FS_FAT_LFN_LAST)
    {
        state->valid = LH_TRUE;
        state->remaining = ord;
        state->capacity = (lh_size_t)ord * CNOR_FS_FAT_LFN_UNITS;
        state->checksum = entry[CNOR_FS_FAT_LFN_CHECKSUM_OFFSET];
    }
    if (!state->valid || ord != state->remaining ||
        entry[CNOR_FS_FAT_LFN_CHECKSUM_OFFSET] != state->checksum)
    {
        cnor_fs_fat_lfn_reset(state);
        return;
    }
    lh_uint16_t *units = state->units + (lh_size_t)(ord - 1u) * CNOR_FS_FAT_LFN_UNITS;
    fragment(units, entry + CNOR_FS_FAT_LFN_NAME1, CNOR_FS_FAT_LFN_NAME1_UNITS);
    units += CNOR_FS_FAT_LFN_NAME1_UNITS;
    fragment(units, entry + CNOR_FS_FAT_LFN_NAME2, CNOR_FS_FAT_LFN_NAME2_UNITS);
    units += CNOR_FS_FAT_LFN_NAME2_UNITS;
    fragment(units, entry + CNOR_FS_FAT_LFN_NAME3, CNOR_FS_FAT_LFN_NAME3_UNITS);
    --state->remaining;
}

/**
 * @brief Validate one complete sequence and measure its name length.
 * @param[in] state Complete long-name sequence.
 * @param[in] entry Following live short directory record.
 * @param[out] length Writable name length in UTF-16 units, unchanged on failure.
 * @return true for a complete sequence with an agreeing checksum and valid padding.
 */
static lh_bool_t
measured(const cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry, lh_size_t *length)
{
    if (!state || !entry || !length || !state->valid || state->remaining ||
        cnor_fs_fat_lfn_checksum(entry) != state->checksum)
    {
        return LH_FALSE;
    }
    lh_size_t used = 0;
    while (used < state->capacity && state->units[used])
    {
        ++used;
    }
    if (used == state->capacity)
    {
        /* A name without a terminator must fill whole records. */
        if (state->capacity > CNOR_FS_FAT_LFN_MAX || state->capacity % CNOR_FS_FAT_LFN_UNITS != 0u)
        {
            return LH_FALSE;
        }
    }
    else
    {
        /* The terminator must stay inside the last record of the sequence. */
        if (used < state->capacity - CNOR_FS_FAT_LFN_UNITS)
        {
            return LH_FALSE;
        }
        for (lh_size_t i = used + 1u; i < state->capacity; ++i)
        {
            if (state->units[i] != CNOR_FS_FAT_LFN_FILL)
            {
                return LH_FALSE;
            }
        }
    }
    if (used > CNOR_FS_FAT_LFN_MAX)
    {
        return LH_FALSE;
    }
    *length = used;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_fat_lfn_length(const cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry, lh_size_t *length)
{
    return measured(state, entry, length);
}

lh_bool_t
cnor_fs_fat_lfn_extract(const cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry, lh_uint16_t *units,
                        lh_size_t capacity, lh_size_t *count)
{
    lh_size_t length = 0;
    if (!units || !count || !measured(state, entry, &length) || length > capacity)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < length; ++i)
    {
        units[i] = state->units[i];
    }
    *count = length;
    return LH_TRUE;
}

/**
 * @brief Compare validated name units with a folded requested component.
 * @param[in] units Name units in logical order.
 * @param[in] count Number of name units.
 * @param[in] name Validated requested component with folded units.
 * @return true only on an exact folded name of the same length.
 */
static lh_bool_t
same_name(const lh_uint16_t *units, lh_size_t count, const cnor_fs_fat_name_t *name)
{
    if (!units || !name || count != name->count)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < count; ++i)
    {
        if (cnor_fs_fat_fold(units[i]) != name->units[i])
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
}

lh_bool_t
cnor_fs_fat_lfn_matches(const cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry,
                        const cnor_fs_fat_name_t *name)
{
    lh_uint16_t units[CNOR_FS_FAT_LFN_MAX];
    lh_size_t count = 0;
    if (!name || !cnor_fs_fat_lfn_extract(state, entry, units, CNOR_FS_FAT_LFN_MAX, &count))
    {
        return LH_FALSE;
    }
    return same_name(units, count, name);
}
