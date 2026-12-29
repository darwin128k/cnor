/**
 * @file
 * @brief UTF-8 component decoding and portable short alias normalization.
 */
#include "adapters/storage/fat/name.h"
#include "adapters/storage/fat/unicode.h"

uint16_t
cnor_fat_fold(uint16_t unit)
{
    return unit >= 'a' && unit <= 'z' ? (uint16_t)(unit - 'a' + 'A') : unit;
}

/**
 * @brief Decode exactly one shortest-form UTF-8 scalar.
 * @param[in,out] cursor Readable terminated input, advanced on success.
 * @param[out] scalar Decoded Unicode scalar.
 * @return true for a valid nonzero scalar.
 */
static bool
decode(const char **cursor, uint32_t *scalar)
{
    const unsigned char *p = (const unsigned char *)*cursor;
    uint32_t value = *p++;
    uint32_t minimum = 0;
    unsigned count = 0;
    if (!value)
    {
        return false;
    }
    if (value <= CNOR_FAT_ASCII_MAX)
    {
        count = 0;
    }
    else if (value >= CNOR_FAT_UTF8_TWO_MIN && value <= CNOR_FAT_UTF8_TWO_MAX)
    {
        value &= CNOR_FAT_UTF8_TWO_MASK;
        count = 1u;
        minimum = CNOR_FAT_UTF8_TWO_SCALAR;
    }
    else if (value >= CNOR_FAT_UTF8_THREE_MIN && value <= CNOR_FAT_UTF8_THREE_MAX)
    {
        value &= CNOR_FAT_UTF8_THREE_MASK;
        count = 2u;
        minimum = CNOR_FAT_UTF8_THREE_SCALAR;
    }
    else if (value >= CNOR_FAT_UTF8_FOUR_MIN && value <= CNOR_FAT_UTF8_FOUR_MAX)
    {
        value &= CNOR_FAT_UTF8_FOUR_MASK;
        count = 3u;
        minimum = CNOR_FAT_UTF16_SUPPLEMENTARY;
    }
    else
    {
        return false;
    }
    while (count--)
    {
        uint8_t byte = *p++;
        if ((byte & CNOR_FAT_UTF8_CONT_MASK) != CNOR_FAT_UTF8_CONT_TAG)
        {
            return false;
        }
        value = (value << CNOR_FAT_UTF8_CONT_BITS) | (byte & CNOR_FAT_UTF8_CONT_PAYLOAD);
    }
    if (value < minimum || value > CNOR_FAT_UNICODE_MAX ||
        (value >= CNOR_FAT_SURROGATE_HIGH && value <= CNOR_FAT_SURROGATE_END))
    {
        return false;
    }
    *cursor = (const char *)p;
    *scalar = value;
    return true;
}

/**
 * @brief Check the filename subset independently of the caller's path validation.
 * @param[in] scalar Decoded Unicode scalar.
 * @return true for a permitted filename character.
 */
static bool
permitted(uint32_t scalar)
{
    if (scalar < ' ' || scalar == CNOR_FAT_ASCII_MAX || scalar == CNOR_FAT_LFN_FILL)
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
    while (*p && *p != '/')
    {
        uint32_t scalar;
        if (!decode(&p, &scalar) || !permitted(scalar) || count == CNOR_FAT_LFN_MAX)
        {
            return false;
        }
        if (scalar < CNOR_FAT_UTF16_SUPPLEMENTARY)
        {
            name->units[count++] = cnor_fat_fold((uint16_t)scalar);
        }
        else
        {
            if (count + 1u >= CNOR_FAT_LFN_MAX)
            {
                return false;
            }
            scalar -= CNOR_FAT_UTF16_SUPPLEMENTARY;
            name->units[count++] =
                (uint16_t)(CNOR_FAT_SURROGATE_HIGH + (scalar >> CNOR_FAT_SURROGATE_BITS));
            name->units[count++] =
                (uint16_t)(CNOR_FAT_SURROGATE_LOW + (scalar & CNOR_FAT_SURROGATE_MASK));
        }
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
