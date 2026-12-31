/**
 * @file
 * @brief UTF-8 component decoding and portable short alias normalization.
 */
#include "cnor/fs/fat/name.h"
#include "lh/core/str/utf8.h"
#include "cnor/fs/utf16.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief ASCII delete character is not a permitted FAT filename unit.
 */
#ifndef CNOR_FS_FAT_NAME_DEL
#    define CNOR_FS_FAT_NAME_DEL 0x7fu
#endif /* CNOR_FS_FAT_NAME_DEL */

/**
 * @brief Largest UTF-8 sequence of one scalar in bytes.
 */
#ifndef CNOR_FS_FAT_UTF8_BYTES
#    define CNOR_FS_FAT_UTF8_BYTES 4u
#endif /* CNOR_FS_FAT_UTF8_BYTES */
/**
 * @brief Upper byte bound for one UTF-8 component before unit conversion.
 */
#ifndef CNOR_FS_FAT_NAME_UTF8_MAX
#    define CNOR_FS_FAT_NAME_UTF8_MAX (CNOR_FS_FAT_LFN_MAX * CNOR_FS_FAT_UTF8_BYTES)
#endif /* CNOR_FS_FAT_NAME_UTF8_MAX */

lh_u16_t
cnor_fs_fat_fold(lh_u16_t unit)
{
    return unit >= 'a' && unit <= 'z' ? (lh_u16_t)(unit - 'a' + 'A') : unit;
}

/**
 * @brief Check the filename subset independently of the caller's path validation.
 * @param[in] scalar Decoded Unicode scalar.
 * @return true for a permitted filename character.
 */
static lh_bool_t
permitted(lh_u32_t scalar)
{
    if (scalar < ' ' || scalar == CNOR_FS_FAT_NAME_DEL || scalar == CNOR_FS_FAT_LFN_FILL)
    {
        return lh_bool_false;
    }
    switch (scalar)
    {
    case '"':
    case '*':
    case '/':
    case ':':
    case '<':
    case '>':
    case '?':
    case '\\':
    case '|':
        return lh_bool_false;
    default:
        return lh_bool_true;
    }
}

/**
 * @brief Check the portable ASCII subset of short aliases.
 * @param[in] value A folded code unit.
 * @return true for a legal ASCII short-name character.
 */
static lh_bool_t
short_character(lh_u16_t value)
{
    if ((value >= 'A' && value <= 'Z') || (value >= '0' && value <= '9'))
    {
        return lh_bool_true;
    }
    switch (value)
    {
    case '$':
    case '%':
    case '\'':
    case '-':
    case '_':
    case '@':
    case '~':
    case '`':
    case '!':
    case '(':
    case ')':
    case '{':
    case '}':
    case '^':
    case '#':
    case '&':
        return lh_bool_true;
    default:
        return lh_bool_false;
    }
}

/**
 * @brief Try to encode a validated component as an ASCII 8.3 alias.
 * @param[in,out] name Validated folded units and writable alias.
 * @return true when the full name is representable as a short alias.
 */
static lh_bool_t
short_alias(cnor_fs_fat_name_t *name)
{
    for (lh_usize_t i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        name->short_name[i] = ' ';
    }
    lh_usize_t stem = 0;
    lh_usize_t extension = 0;
    lh_bool_t dot = lh_bool_false;
    for (lh_usize_t i = 0; i < name->count; ++i)
    {
        lh_u16_t value = name->units[i];
        if (value == '.')
        {
            if (dot || !stem)
            {
                return lh_bool_false;
            }
            dot = lh_bool_true;
        }
        else
        {
            if (!short_character(value) || (!dot && stem == CNOR_FS_FAT_BASE_BYTES) ||
                (dot && extension == CNOR_FS_FAT_EXT_BYTES))
            {
                return lh_bool_false;
            }
            if (dot)
            {
                name->short_name[CNOR_FS_FAT_BASE_BYTES + extension++] = (lh_u8_t)value;
            }
            else
            {
                name->short_name[stem++] = (lh_u8_t)value;
            }
        }
    }
    return stem && (!dot || extension);
}

lh_bool_t
cnor_fs_fat_name_parse(const char **path, cnor_fs_fat_name_t *name)
{
    const char *p = *path;
    lh_usize_t count = 0;
    lh_usize_t remaining = 0;
    while (p[remaining] && p[remaining] != '/')
    {
        if (remaining == CNOR_FS_FAT_NAME_UTF8_MAX)
        {
            return lh_bool_false;
        }
        ++remaining;
    }
    while (remaining)
    {
        lh_u32_t scalar;
        lh_u32_t used;
        if (!lh_str_utf8_try_decode(p, remaining, 0, &scalar, &used) || !permitted(scalar))
        {
            return lh_bool_false;
        }
        lh_usize_t units =
            cnor_fs_utf16_encode(scalar, name->units + count, CNOR_FS_FAT_LFN_MAX - count);
        if (!units)
        {
            return lh_bool_false;
        }
        for (lh_usize_t i = 0; i < units; ++i)
        {
            name->units[count + i] = cnor_fs_fat_fold(name->units[count + i]);
        }
        count += units;
        p += used;
        remaining -= used;
    }
    if (!count || name->units[count - 1u] == '.' || name->units[count - 1u] == ' ')
    {
        return lh_bool_false;
    }
    name->count = count;
    name->short_valid = short_alias(name);
    *path = *p == '/' ? p + 1 : p;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_short_matches(const lh_u8_t *entry, const cnor_fs_fat_name_t *name)
{
    if (!name->short_valid)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        if (entry[i] != name->short_name[i])
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}
