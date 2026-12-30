/**
 * @file
 * @brief UTF-8 component decoding and portable short alias normalization.
 */
#include "adapters/storage/fat/name.h"
#include "cnor/text/utf8.h"
#include "cnor/text/utf16.h"

/**
 * @brief ASCII delete character is not a permitted FAT filename unit.
 */
#ifndef CNOR_FAT_NAME_DEL
#    define CNOR_FAT_NAME_DEL 0x7fu
#endif

/**
 * @brief Upper byte bound for one UTF-8 component before unit conversion.
 */
#ifndef CNOR_FAT_NAME_UTF8_MAX
#    define CNOR_FAT_NAME_UTF8_MAX (CNOR_FAT_LFN_MAX * CNOR_TEXT_UTF8_MAX_BYTES)
#endif

uint16_t
cnor_fat_fold(uint16_t unit)
{
    return unit >= 'a' && unit <= 'z' ? (uint16_t)(unit - 'a' + 'A') : unit;
}

/**
 * @brief Check the filename subset independently of the caller's path validation.
 * @param[in] scalar Decoded Unicode scalar.
 * @return true for a permitted filename character.
 */
static bool
permitted(uint32_t scalar)
{
    if (scalar < ' ' || scalar == CNOR_FAT_NAME_DEL || scalar == CNOR_FAT_LFN_FILL)
    {
        return false;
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
        return false;
    default:
        return true;
    }
}

/**
 * @brief Check the portable ASCII subset of short aliases.
 * @param[in] value A folded code unit.
 * @return true for a legal ASCII short-name character.
 */
static bool
short_character(uint16_t value)
{
    if ((value >= 'A' && value <= 'Z') || (value >= '0' && value <= '9'))
    {
        return true;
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
        return true;
    default:
        return false;
    }
}

/**
 * @brief Try to encode a validated component as an ASCII 8.3 alias.
 * @param[in,out] name Validated folded units and writable alias.
 * @return true when the full name is representable as a short alias.
 */
static bool
short_alias(cnor_fat_name_t *name)
{
    for (size_t i = 0; i < CNOR_FAT_NAME_BYTES; ++i)
    {
        name->short_name[i] = ' ';
    }
    size_t stem = 0;
    size_t extension = 0;
    bool dot = false;
    for (size_t i = 0; i < name->count; ++i)
    {
        uint16_t value = name->units[i];
        if (value == '.')
        {
            if (dot || !stem)
            {
                return false;
            }
            dot = true;
        }
        else
        {
            if (!short_character(value) || (!dot && stem == CNOR_FAT_BASE_BYTES) ||
                (dot && extension == CNOR_FAT_EXT_BYTES))
            {
                return false;
            }
            if (dot)
            {
                name->short_name[CNOR_FAT_BASE_BYTES + extension++] = (uint8_t)value;
            }
            else
            {
                name->short_name[stem++] = (uint8_t)value;
            }
        }
    }
    return stem && (!dot || extension);
}

bool
cnor_fat_name_parse(const char **path, cnor_fat_name_t *name)
{
    const char *p = *path;
    size_t count = 0;
    size_t remaining = 0;
    while (p[remaining] && p[remaining] != '/')
    {
        if (remaining == CNOR_FAT_NAME_UTF8_MAX)
        {
            return false;
        }
        ++remaining;
    }
    while (remaining)
    {
        uint32_t scalar;
        size_t used = cnor_text_utf8_decode((const uint8_t *)p, remaining, &scalar);
        if (!used || !permitted(scalar))
        {
            return false;
        }
        size_t units =
            cnor_text_utf16_encode(scalar, name->units + count, CNOR_FAT_LFN_MAX - count);
        if (!units)
        {
            return false;
        }
        for (size_t i = 0; i < units; ++i)
        {
            name->units[count + i] = cnor_fat_fold(name->units[count + i]);
        }
        count += units;
        p += used;
        remaining -= used;
    }
    if (!count || name->units[count - 1u] == '.' || name->units[count - 1u] == ' ')
    {
        return false;
    }
    name->count = count;
    name->short_valid = short_alias(name);
    *path = *p == '/' ? p + 1 : p;
    return true;
}

bool
cnor_fat_short_matches(const uint8_t *entry, const cnor_fat_name_t *name)
{
    if (!name->short_valid)
    {
        return false;
    }
    for (size_t i = 0; i < CNOR_FAT_NAME_BYTES; ++i)
    {
        if (entry[i] != name->short_name[i])
        {
            return false;
        }
    }
    return true;
}
