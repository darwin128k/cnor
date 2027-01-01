/**
 * @file
 * @brief Derive, number and recognize short aliases.
 */
#include "cnor/fs/fat/alias.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/name.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Base of the printed number.
 */
#ifndef CNOR_FS_FAT_ALIAS_BASE
#    define CNOR_FS_FAT_ALIAS_BASE 10u
#endif /* CNOR_FS_FAT_ALIAS_BASE */

void
cnor_fs_fat_alias_derive(const cnor_fs_fat_name_t *name, lh_u8_t *basis)
{
    lh_usize_t dot = name->count;
    lh_usize_t start = 0;
    lh_usize_t used = 0;
    lh_usize_t limit = CNOR_FS_FAT_BASE_BYTES;
    for (lh_usize_t i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        basis[i] = ' ';
    }
    /* A leading dot does not start an extension. */
    while (start < name->count && name->units[start] == '.')
    {
        ++start;
    }
    for (lh_usize_t i = start; i < name->count; ++i)
    {
        dot = name->units[i] == '.' ? i : dot;
    }
    for (lh_usize_t i = start; i < name->count; ++i)
    {
        lh_u16_t unit = name->units[i];
        if (i == dot)
        {
            used = CNOR_FS_FAT_BASE_BYTES;
            limit = CNOR_FS_FAT_NAME_BYTES;
        }
        else if (unit != '.' && unit != ' ' && used < limit)
        {
            basis[used++] = cnor_fs_fat_short_character(unit) ? (lh_u8_t)unit : (lh_u8_t)'_';
        }
    }
    if (basis[0] == ' ')
    {
        basis[0] = '_';
    }
}

void
cnor_fs_fat_alias_number(const lh_u8_t *basis, lh_u32_t number, lh_u8_t *alias)
{
    lh_u32_t power = 1u;
    lh_usize_t width = 1u;
    lh_usize_t used = 0;
    while (power * CNOR_FS_FAT_ALIAS_BASE <= number)
    {
        power *= CNOR_FS_FAT_ALIAS_BASE;
        ++width;
    }
    for (lh_usize_t i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        alias[i] = i < CNOR_FS_FAT_BASE_BYTES ? ' ' : basis[i];
    }
    while (used < CNOR_FS_FAT_BASE_BYTES - width - 1u && basis[used] != ' ')
    {
        alias[used] = basis[used];
        ++used;
    }
    alias[used++] = '~';
    /* Print by subtraction: native targets link no division runtime. */
    while (width--)
    {
        lh_u8_t digit = '0';
        power = 1u;
        for (lh_usize_t i = 0; i < width; ++i)
        {
            power *= CNOR_FS_FAT_ALIAS_BASE;
        }
        while (number >= power)
        {
            number -= power;
            ++digit;
        }
        alias[used++] = digit;
    }
}

lh_u32_t
cnor_fs_fat_alias_recognize(const lh_u8_t *basis, const lh_u8_t *alias)
{
    lh_u8_t expected[CNOR_FS_FAT_NAME_BYTES];
    lh_u32_t number = 0;
    lh_usize_t i = 0;
    while (i < CNOR_FS_FAT_BASE_BYTES && alias[i] != '~')
    {
        ++i;
    }
    while (++i < CNOR_FS_FAT_BASE_BYTES && alias[i] >= '0' && alias[i] <= '9')
    {
        number = number * CNOR_FS_FAT_ALIAS_BASE + (lh_u32_t)(alias[i] - '0');
    }
    if (!number || number > CNOR_FS_FAT_ALIAS_MAX)
    {
        return 0;
    }
    cnor_fs_fat_alias_number(basis, number, expected);
    for (i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        if (alias[i] != expected[i])
        {
            return 0;
        }
    }
    return number;
}
