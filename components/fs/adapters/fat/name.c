/**
 * @file
 * @brief UTF-8 component decoding and portable short alias normalization.
 */
#include "cnor/fs/fat/name.h"
#include "lh/text/utf8.h"
#include "lh/text/utf16.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief ASCII delete character is not a permitted FAT filename unit.
 */
#ifndef CNOR_FS_FAT_NAME_DEL
#    define CNOR_FS_FAT_NAME_DEL 0x7fu
#endif /* CNOR_FS_FAT_NAME_DEL */

/**
 * @brief Upper byte bound for one UTF-8 component before unit conversion.
 */
#ifndef CNOR_FS_FAT_NAME_UTF8_MAX
#    define CNOR_FS_FAT_NAME_UTF8_MAX (CNOR_FS_FAT_LFN_MAX * LH_TEXT_UTF8_MAX_BYTES)
#endif /* CNOR_FS_FAT_NAME_UTF8_MAX */

lh_uint16_t
cnor_fs_fat_fold(lh_uint16_t unit)
{
    return unit >= 'a' && unit <= 'z' ? (lh_uint16_t)(unit - 'a' + 'A') : unit;
}

/**
 * @brief Check the filename subset independently of the caller's path validation.
 * @param[in] scalar Decoded Unicode scalar.
 * @return true for a permitted filename character.
 */
static lh_bool_t
permitted(lh_uint32_t scalar)
{
    if (scalar < ' ' || scalar == CNOR_FS_FAT_NAME_DEL || scalar == CNOR_FS_FAT_LFN_FILL)
    {
        return LH_FALSE;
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
        return LH_FALSE;
    default:
        return LH_TRUE;
    }
}

/**
 * @brief Check the portable ASCII subset of short aliases.
 * @param[in] value A folded code unit.
 * @return true for a legal ASCII short-name character.
 */
static lh_bool_t
short_character(lh_uint16_t value)
{
    if ((value >= 'A' && value <= 'Z') || (value >= '0' && value <= '9'))
    {
        return LH_TRUE;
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
        return LH_TRUE;
    default:
        return LH_FALSE;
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
    for (lh_size_t i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        name->short_name[i] = ' ';
    }
    lh_size_t stem = 0;
    lh_size_t extension = 0;
    lh_bool_t dot = LH_FALSE;
    for (lh_size_t i = 0; i < name->count; ++i)
    {
        lh_uint16_t value = name->units[i];
        if (value == '.')
        {
            if (dot || !stem)
            {
                return LH_FALSE;
            }
            dot = LH_TRUE;
        }
        else
        {
            if (!short_character(value) || (!dot && stem == CNOR_FS_FAT_BASE_BYTES) ||
                (dot && extension == CNOR_FS_FAT_EXT_BYTES))
            {
                return LH_FALSE;
            }
            if (dot)
            {
                name->short_name[CNOR_FS_FAT_BASE_BYTES + extension++] = (lh_uint8_t)value;
            }
            else
            {
                name->short_name[stem++] = (lh_uint8_t)value;
            }
        }
    }
    return stem && (!dot || extension);
}

lh_bool_t
cnor_fs_fat_name_parse(const char **path, cnor_fs_fat_name_t *name)
{
    const char *p = *path;
    lh_size_t count = 0;
    lh_size_t remaining = 0;
    while (p[remaining] && p[remaining] != '/')
    {
        if (remaining == CNOR_FS_FAT_NAME_UTF8_MAX)
        {
            return LH_FALSE;
        }
        ++remaining;
    }
    while (remaining)
    {
        lh_uint32_t scalar;
        lh_size_t used = lh_text_utf8_decode((const lh_uint8_t *)p, remaining, &scalar);
        if (!used || !permitted(scalar))
        {
            return LH_FALSE;
        }
        lh_size_t units =
            lh_text_utf16_encode(scalar, name->units + count, CNOR_FS_FAT_LFN_MAX - count);
        if (!units)
        {
            return LH_FALSE;
        }
        for (lh_size_t i = 0; i < units; ++i)
        {
            name->units[count + i] = cnor_fs_fat_fold(name->units[count + i]);
        }
        count += units;
        p += used;
        remaining -= used;
    }
    if (!count || name->units[count - 1u] == '.' || name->units[count - 1u] == ' ')
    {
        return LH_FALSE;
    }
    name->count = count;
    name->short_valid = short_alias(name);
    *path = *p == '/' ? p + 1 : p;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_fat_short_matches(const lh_uint8_t *entry, const cnor_fs_fat_name_t *name)
{
    if (!name->short_valid)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < CNOR_FS_FAT_NAME_BYTES; ++i)
    {
        if (entry[i] != name->short_name[i])
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
}
