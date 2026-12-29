/**
 * @file
 * @brief Canonical short-name encoding and directory lookup.
 */
#include "adapters/storage/fat16/directory.h"
#include "adapters/storage/fat16/chain.h"
#include "adapters/storage/fat16/layout.h"
#include "adapters/storage/fat16/format.h"

/**
 * @brief Normalize the supported portable ASCII subset of short names.
 * @param[in] value One pathname byte.
 * @return Uppercase name byte, or zero for an unsupported character.
 */
static uint8_t
short_character(uint8_t value)
{
    if (value >= 'a' && value <= 'z')
    {
        return (uint8_t)(value - 'a' + 'A');
    }
    if ((value >= 'A' && value <= 'Z') || (value >= '0' && value <= '9'))
    {
        return value;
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
        return value;
    default:
        return 0;
    }
}

/**
 * @brief Match an ordinary live short directory entry.
 * @param[in] entry Readable complete directory entry.
 * @param[in] name Padded normalized requested name.
 * @return true for an exact regular-file or directory name.
 */
static bool
matches(const uint8_t *entry, const uint8_t *name)
{
    if (!entry[0] || entry[0] == CNOR_FAT16_DELETED ||
        (entry[CNOR_FAT16_ATTR_OFFSET] & (CNOR_FAT16_ATTR_VOLUME | CNOR_FAT16_ATTR_RESERVED)))
    {
        return false;
    }
    for (size_t i = 0; i < CNOR_FAT16_NAME_BYTES; ++i)
    {
        if (entry[i] != name[i])
        {
            return false;
        }
    }
    return true;
}

bool
cnor_fat16_short_name(const char **path, uint8_t *name)
{
    for (size_t i = 0; i < CNOR_FAT16_NAME_BYTES; ++i)
    {
        name[i] = ' ';
    }
    const char *p = *path;
    size_t stem = 0;
    size_t extension = 0;
    bool dot = false;
    while (*p && *p != '/')
    {
        if (*p == '.')
        {
            if (dot || !stem)
            {
                return false;
            }
            dot = true;
        }
        else
        {
            uint8_t value = short_character((uint8_t)*p);
            if (!value || (!dot && stem == CNOR_FAT16_BASE_BYTES) ||
                (dot && extension == CNOR_FAT16_EXT_BYTES))
            {
                return false;
            }
            if (dot)
            {
                name[CNOR_FAT16_BASE_BYTES + extension++] = value;
            }
            else
            {
                name[stem++] = value;
            }
        }
        ++p;
    }
    if (!stem || (dot && !extension))
    {
        return false;
    }
    *path = *p == '/' ? p + 1 : p;
    return true;
}

bool
cnor_fat16_lookup(const cnor_fat16_t *volume, uint16_t directory, const uint8_t *name,
                  uint8_t *result)
{
    uint32_t clusters = 1u;
    if (directory && !cnor_fat16_chain_length(volume, directory, 0, &clusters))
    {
        return false;
    }
    uint32_t entries = directory ? volume->geometry.cluster_bytes / CNOR_FAT16_ENTRY_BYTES
                                 : volume->geometry.root_entries;
    bool found = false;
    for (uint32_t i = 0; i < clusters; ++i)
    {
        uint64_t offset =
            directory ? cnor_fat16_cluster_offset(volume, directory) : volume->geometry.root;
        for (uint32_t j = 0; j < entries; ++j)
        {
            uint8_t entry[CNOR_FAT16_ENTRY_BYTES];
            if (!cnor_fat16_read_bytes(volume, offset + (uint64_t)j * CNOR_FAT16_ENTRY_BYTES, entry,
                                       sizeof(entry)))
            {
                return false;
            }
            if (!entry[0])
            {
                return found;
            }
            if (matches(entry, name))
            {
                if (found)
                {
                    return false;
                }
                for (size_t k = 0; k < sizeof(entry); ++k)
                {
                    result[k] = entry[k];
                }
                found = true;
            }
        }
        if (i + 1u < clusters && !cnor_fat16_next_cluster(volume, directory, &directory))
        {
            return false;
        }
    }
    return found;
}
