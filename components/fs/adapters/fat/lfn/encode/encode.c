/**
 * @file
 * @brief Cut a UTF-8 name into long-name records without storing it as a whole.
 */
#include "cnor/fs/fat/lfn/encode.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/utf16.h"
#include "lh/core/bit/endian.h"
#include "lh/core/str/utf8.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Most UTF-16 units of one scalar.
 */
#ifndef CNOR_FS_FAT_LFN_ENCODE_PAIR
#    define CNOR_FS_FAT_LFN_ENCODE_PAIR 2u
#endif /* CNOR_FS_FAT_LFN_ENCODE_PAIR */

/**
 * @brief Find the place of a unit in a record, which has three separate name fields.
 * @param[in] index Unit within the record.
 * @return Byte offset.
 */
static lh_usize_t
place(lh_usize_t index)
{
    if (index < CNOR_FS_FAT_LFN_NAME1_UNITS)
    {
        return CNOR_FS_FAT_LFN_NAME1 + index * sizeof(lh_u16_t);
    }
    index -= CNOR_FS_FAT_LFN_NAME1_UNITS;
    if (index < CNOR_FS_FAT_LFN_NAME2_UNITS)
    {
        return CNOR_FS_FAT_LFN_NAME2 + index * sizeof(lh_u16_t);
    }
    return CNOR_FS_FAT_LFN_NAME3 + (index - CNOR_FS_FAT_LFN_NAME2_UNITS) * sizeof(lh_u16_t);
}

lh_bool_t
cnor_fs_fat_lfn_encode(const char *component, lh_u8_t ordinal, lh_u8_t checksum, lh_u8_t *record)
{
    lh_usize_t first = (lh_usize_t)(ordinal - 1u) * CNOR_FS_FAT_LFN_UNITS;
    lh_usize_t count = 0;
    lh_usize_t remaining = 0;
    for (lh_usize_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
    {
        record[i] = 0;
    }
    while (component[remaining] && component[remaining] != '/')
    {
        ++remaining;
    }
    while (remaining)
    {
        lh_u16_t units[CNOR_FS_FAT_LFN_ENCODE_PAIR];
        lh_u32_t scalar;
        lh_u32_t used;
        if (!lh_str_utf8_try_decode(component, remaining, 0, &scalar, &used))
        {
            return lh_bool_false;
        }
        lh_usize_t added = cnor_fs_utf16_encode(scalar, units, CNOR_FS_FAT_LFN_ENCODE_PAIR);
        for (lh_usize_t i = 0; i < added; ++i, ++count)
        {
            if (count >= first && count - first < CNOR_FS_FAT_LFN_UNITS)
            {
                lh_bit_pack_le16(units[i], record + place(count - first));
            }
        }
        component += used;
        remaining -= used;
    }
    if (count <= first)
    {
        return lh_bool_false;
    }
    /* One zero ends the name, unless it fills the record; the rest is padding. */
    for (lh_usize_t i = count - first + 1u; i < CNOR_FS_FAT_LFN_UNITS; ++i)
    {
        lh_bit_pack_le16(CNOR_FS_FAT_LFN_FILL, record + place(i));
    }
    record[0] = count - first <= CNOR_FS_FAT_LFN_UNITS ? ordinal | CNOR_FS_FAT_LFN_LAST : ordinal;
    record[CNOR_FS_FAT_ATTR_OFFSET] = CNOR_FS_FAT_LFN_ATTR;
    record[CNOR_FS_FAT_LFN_CHECKSUM_OFFSET] = checksum;
    return lh_bool_true;
}
