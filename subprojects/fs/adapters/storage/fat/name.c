/**
 * @file
 * @brief UTF-8 component decoding and portable short alias normalization.
 */
#include "adapters/storage/fat/name.h"
#include "cnor/text/utf8.h"
#include "cnor/text/utf16.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief ASCII delete character is not a permitted FAT filename unit.
 */
#ifndef CNOR_FAT_NAME_DEL
#    define CNOR_FAT_NAME_DEL 0x7fu

#endif /* CNOR_FAT_NAME_DEL */

/**
 * @brief Upper byte bound for one UTF-8 component before unit conversion.
 */
#ifndef CNOR_FAT_NAME_UTF8_MAX
#    define CNOR_FAT_NAME_UTF8_MAX (CNOR_FAT_LFN_MAX * CNOR_TEXT_UTF8_MAX_BYTES)

#endif /* CNOR_FAT_NAME_UTF8_MAX */

cnor_uint16_t
cnor_fat_fold(cnor_uint16_t unit)
{
    return unit >= 'a' && unit <= 'z' ? (cnor_uint16_t)(unit - 'a' + 'A') : unit;
}

/**
 * @brief Check the filename subset independently of the caller's path validation.
 * @param[in] scalar Decoded Unicode scalar.
 * @return true for a permitted filename character.
 */
static cnor_bool_t
permitted(cnor_uint32_t scalar)
{
    if (scalar < ' ' || scalar == CNOR_FAT_NAME_DEL || scalar == CNOR_FAT_LFN_FILL)
    {
        return CNOR_FALSE;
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
        return CNOR_FALSE;
    default:
        return CNOR_TRUE;
    }
}

/**
 * @brief Check the portable ASCII subset of short aliases.
 * @param[in] value A folded code unit.
 * @return true for a legal ASCII short-name character.
 */
static cnor_bool_t
short_character(cnor_uint16_t value)
{
    if ((value >= 'A' && value <= 'Z') || (value >= '0' && value <= '9'))
    {
        return CNOR_TRUE;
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
        return CNOR_TRUE;
    default:
        return CNOR_FALSE;
    }
}

/**
 * @brief Try to encode a validated component as an ASCII 8.3 alias.
 * @param[in,out] name Validated folded units and writable alias.
 * @return true when the full name is representable as a short alias.
 */
static cnor_bool_t
short_alias(cnor_fat_name_t *name)
{
    for (cnor_size_t i = 0; i < CNOR_FAT_NAME_BYTES; ++i)
    {
        name->short_name[i] = ' ';
    }
    cnor_size_t stem = 0;
    cnor_size_t extension = 0;
    cnor_bool_t dot = CNOR_FALSE;
    for (cnor_size_t i = 0; i < name->count; ++i)
    {
        cnor_uint16_t value = name->units[i];
        if (value == '.')
        {
            if (dot || !stem)
            {
                return CNOR_FALSE;
            }
            dot = CNOR_TRUE;
        }
        else
        {
            if (!short_character(value) || (!dot && stem == CNOR_FAT_BASE_BYTES) ||
                (dot && extension == CNOR_FAT_EXT_BYTES))
            {
                return CNOR_FALSE;
            }
            if (dot)
            {
                name->short_name[CNOR_FAT_BASE_BYTES + extension++] = (cnor_uint8_t)value;
            }
            else
            {
                name->short_name[stem++] = (cnor_uint8_t)value;
            }
        }
    }
    return stem && (!dot || extension);
}

cnor_bool_t
cnor_fat_name_parse(const char **path, cnor_fat_name_t *name)
{
    const char *p = *path;
    cnor_size_t count = 0;
    cnor_size_t remaining = 0;
    while (p[remaining] && p[remaining] != '/')
    {
        if (remaining == CNOR_FAT_NAME_UTF8_MAX)
        {
            return CNOR_FALSE;
        }
        ++remaining;
    }
    while (remaining)
    {
        cnor_uint32_t scalar;
        cnor_size_t used = cnor_text_utf8_decode((const cnor_uint8_t *)p, remaining, &scalar);
        if (!used || !permitted(scalar))
        {
            return CNOR_FALSE;
        }
        cnor_size_t units =
            cnor_text_utf16_encode(scalar, name->units + count, CNOR_FAT_LFN_MAX - count);
        if (!units)
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t i = 0; i < units; ++i)
        {
            name->units[count + i] = cnor_fat_fold(name->units[count + i]);
        }
        count += units;
        p += used;
        remaining -= used;
    }
    if (!count || name->units[count - 1u] == '.' || name->units[count - 1u] == ' ')
    {
        return CNOR_FALSE;
    }
    name->count = count;
    name->short_valid = short_alias(name);
    *path = *p == '/' ? p + 1 : p;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fat_short_matches(const cnor_uint8_t *entry, const cnor_fat_name_t *name)
{
    if (!name->short_valid)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < CNOR_FAT_NAME_BYTES; ++i)
    {
        if (entry[i] != name->short_name[i])
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}
