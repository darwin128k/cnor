/**
 * @file
 * @brief Parse and validate bounded big-endian flattened tree blocks.
 */
#include "adapters/description/fdt/fdt.h"
#include "adapters/description/fdt/format.h"
#include "lh/text.h"
#include "lh/bit/endian.h"
#include "lh/math/align.h"
#include "lh/math/range.h"
#include "lh/memory/bytes.h"
#include "lh/memory/view.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/bool.h"
#include "lh/null.h"

/**
 * @brief Decoded structure token with bounded borrowed data.
 */
struct token
{
    /**
     * @brief Native token code.
     */
    lh_uint32_t kind;
    /**
     * @brief Next token offset.
     */
    lh_size_t next;
    /**
     * @brief Name of node or property, otherwise null.
     */
    const char *name;
    /**
     * @brief Property payload, when present.
     */
    cnor_fdt_property_t property;
};
/**
 * @brief Alias for a decoded token.
 */
typedef struct token token_t;

/**
 * @brief Advance over a payload and its zero alignment padding.
 * @param[in] view Valid block bounds.
 * @param[in,out] pos Current structure offset, advanced on success.
 * @param[in] length Payload extent in bytes.
 * @return true if payload and padding fit.
 */
static lh_bool_t
advance(const cnor_fdt_t *view, lh_size_t *pos, lh_size_t length)
{
    lh_size_t aligned;
    if (!lh_math_align_up_size(length, CNOR_FDT_CELL_BYTES, &aligned) ||
        !lh_math_range_size(view->structure_size, *pos, aligned) ||
        !lh_memory_bytes_is_zero(view->structure + *pos + length, aligned - length))
    {
        return LH_FALSE;
    }
    *pos += aligned;
    return LH_TRUE;
}

/**
 * @brief Decode one token without reading beyond either block.
 * @param[in] view Candidate block bounds.
 * @param[in] pos Structure token offset.
 * @param[out] token Writable decoded token.
 * @return true on successful decoding.
 */
static lh_bool_t
decode(const cnor_fdt_t *view, lh_size_t pos, token_t *token)
{
    if (!view || pos % CNOR_FDT_CELL_BYTES)
    {
        return LH_FALSE;
    }
    const lh_uint8_t *cell =
        lh_memory_view_read(view->structure, view->structure_size, pos, CNOR_FDT_CELL_BYTES);
    if (!cell)
    {
        return LH_FALSE;
    }
    token->kind = lh_bit_endian_read_be32(cell);
    pos += CNOR_FDT_CELL_BYTES;
    token->name = LH_NULL;
    token->property.bytes = LH_NULL;
    token->property.size = 0;
    switch (token->kind)
    {
    case CNOR_FDT_BEGIN_NODE:
    {
        lh_size_t length = lh_text_terminated(view->structure + pos, view->structure_size - pos);
        token->name = (const char *)(view->structure + pos);
        if (!length || !advance(view, &pos, length))
        {
            return LH_FALSE;
        }
        break;
    }
    case CNOR_FDT_PROP:
    {
        if (view->structure_size - pos < 2u * CNOR_FDT_CELL_BYTES)
        {
            return LH_FALSE;
        }
        lh_uint32_t length = lh_bit_endian_read_be32(view->structure + pos);
        lh_uint32_t name = lh_bit_endian_read_be32(view->structure + pos + CNOR_FDT_CELL_BYTES);
        pos += 2u * CNOR_FDT_CELL_BYTES;
        if (name >= view->strings_size || !view->strings[name] ||
            !lh_text_terminated(view->strings + name, view->strings_size - name) ||
            length > view->structure_size - pos)
        {
            return LH_FALSE;
        }
        token->name = (const char *)(view->strings + name);
        token->property.bytes = view->structure + pos;
        token->property.size = length;
        if (!advance(view, &pos, length))
        {
            return LH_FALSE;
        }
        break;
    }
    case CNOR_FDT_END_NODE:
    case CNOR_FDT_NOP:
    case CNOR_FDT_END:
        break;
    default:
        return LH_FALSE;
    }
    token->next = pos;
    return LH_TRUE;
}

lh_bool_t
cnor_fdt_open(cnor_fdt_t *view, const void *bytes, lh_size_t size)
{
    const lh_uint8_t *p = bytes;
    if (!view || !p || size < CNOR_FDT_HEADER_SIZE ||
        lh_bit_endian_read_be32(p) != CNOR_FDT_MAGIC ||
        lh_bit_endian_read_be32(p + CNOR_FDT_VERSION_OFFSET) != CNOR_FDT_VERSION ||
        lh_bit_endian_read_be32(p + CNOR_FDT_COMPAT_OFFSET) != CNOR_FDT_COMPAT_VERSION)
    {
        return LH_FALSE;
    }
    lh_uint32_t total = lh_bit_endian_read_be32(p + CNOR_FDT_TOTAL_OFFSET);
    lh_uint32_t structure = lh_bit_endian_read_be32(p + CNOR_FDT_STRUCT_OFFSET);
    lh_uint32_t strings = lh_bit_endian_read_be32(p + CNOR_FDT_STRINGS_OFFSET);
    lh_uint32_t reserve = lh_bit_endian_read_be32(p + CNOR_FDT_RESERVE_OFFSET);
    lh_uint32_t structure_size = lh_bit_endian_read_be32(p + CNOR_FDT_STRUCT_SIZE_OFFSET);
    lh_uint32_t strings_size = lh_bit_endian_read_be32(p + CNOR_FDT_STRINGS_SIZE_OFFSET);
    if (total > size || total < CNOR_FDT_HEADER_SIZE || reserve < CNOR_FDT_HEADER_SIZE ||
        reserve % CNOR_FDT_RESERVE_ALIGNMENT || reserve > structure ||
        structure % CNOR_FDT_CELL_BYTES || structure > strings || strings > total ||
        structure_size > strings - structure || structure_size % CNOR_FDT_CELL_BYTES ||
        strings_size > total - strings)
    {
        return LH_FALSE;
    }
    lh_bool_t ended = LH_FALSE;
    for (lh_size_t i = reserve; structure - i >= CNOR_FDT_RESERVE_ENTRY_BYTES;
         i += CNOR_FDT_RESERVE_ENTRY_BYTES)
    {
        if (!(lh_bit_endian_read_be32(p + i) | lh_bit_endian_read_be32(p + i + 4u) |
              lh_bit_endian_read_be32(p + i + 8u) | lh_bit_endian_read_be32(p + i + 12u)))
        {
            ended = LH_TRUE;
            break;
        }
    }
    if (!ended)
    {
        return LH_FALSE;
    }
    cnor_fdt_t candidate = {p + structure, structure_size, p + strings, strings_size, LH_SIZE_MAX};
    lh_bool_t child_seen[CNOR_FDT_MAX_DEPTH];
    lh_size_t depth = 0, pos = 0;
    token_t token;
    while (decode(&candidate, pos, &token))
    {
        switch (token.kind)
        {
        case CNOR_FDT_BEGIN_NODE:
            if (depth == CNOR_FDT_MAX_DEPTH)
            {
                return LH_FALSE;
            }
            if (!depth)
            {
                if (candidate.root != LH_SIZE_MAX || *token.name)
                {
                    return LH_FALSE;
                }
                candidate.root = pos;
            }
            else
            {
                if (!*token.name)
                {
                    return LH_FALSE;
                }
                for (const char *name = token.name; *name; ++name)
                {
                    if (*name == '/')
                    {
                        return LH_FALSE;
                    }
                }
                child_seen[depth - 1u] = LH_TRUE;
            }
            child_seen[depth++] = LH_FALSE;
            break;
        case CNOR_FDT_PROP:
            if (!depth || child_seen[depth - 1u])
            {
                return LH_FALSE;
            }
            break;
        case CNOR_FDT_END_NODE:
            if (!depth)
            {
                return LH_FALSE;
            }
            --depth;
            break;
        case CNOR_FDT_END:
            if (depth || candidate.root == LH_SIZE_MAX || token.next != candidate.structure_size)
            {
                return LH_FALSE;
            }
            *view = candidate;
            return LH_TRUE;
        default:
            break;
        }
        pos = token.next;
    }
    return LH_FALSE;
}

lh_size_t
cnor_fdt_child(const cnor_fdt_t *view, lh_size_t parent, const char *name)
{
    token_t token;
    if (!name || !*name || !decode(view, parent, &token) || token.kind != CNOR_FDT_BEGIN_NODE)
    {
        return LH_SIZE_MAX;
    }
    lh_size_t result = LH_SIZE_MAX, depth = 0, pos = token.next;
    while (decode(view, pos, &token))
    {
        if (token.kind == CNOR_FDT_BEGIN_NODE)
        {
            if (!depth && lh_text_equal(token.name, name))
            {
                if (result != LH_SIZE_MAX)
                {
                    return LH_SIZE_MAX;
                }
                result = pos;
            }
            ++depth;
        }
        else if (token.kind == CNOR_FDT_END_NODE)
        {
            if (!depth)
            {
                return result;
            }
            --depth;
        }
        else if (token.kind == CNOR_FDT_END)
        {
            break;
        }
        pos = token.next;
    }
    return LH_SIZE_MAX;
}

cnor_fdt_result_t
cnor_fdt_property(const cnor_fdt_t *view, lh_size_t node, const char *name,
                  cnor_fdt_property_t *property)
{
    token_t token;
    if (!property || !name || !*name || !decode(view, node, &token) ||
        token.kind != CNOR_FDT_BEGIN_NODE)
    {
        return CNOR_FDT_INVALID;
    }
    lh_bool_t found = LH_FALSE;
    cnor_fdt_property_t value;
    lh_size_t pos = token.next;
    while (decode(view, pos, &token))
    {
        if (token.kind == CNOR_FDT_PROP && lh_text_equal(token.name, name))
        {
            if (found)
            {
                return CNOR_FDT_INVALID;
            }
            found = LH_TRUE;
            value = token.property;
        }
        else if (token.kind == CNOR_FDT_BEGIN_NODE || token.kind == CNOR_FDT_END_NODE)
        {
            if (found)
            {
                *property = value;
            }
            return found ? CNOR_FDT_FOUND : CNOR_FDT_ABSENT;
        }
        pos = token.next;
    }
    return CNOR_FDT_INVALID;
}

lh_bool_t
cnor_fdt_cell(const cnor_fdt_property_t *property, lh_size_t index, lh_uint32_t *cell)
{
    if (!property || !property->bytes || !cell || property->size % CNOR_FDT_CELL_BYTES ||
        index >= property->size / CNOR_FDT_CELL_BYTES)
    {
        return LH_FALSE;
    }
    *cell = lh_bit_endian_read_be32(property->bytes + index * CNOR_FDT_CELL_BYTES);
    return LH_TRUE;
}

lh_bool_t
cnor_fdt_strings(const cnor_fdt_property_t *property, const char **strings, lh_size_t capacity,
                 lh_size_t *count)
{
    if (!property || !property->bytes || !property->size || !strings || !capacity || !count)
    {
        return LH_FALSE;
    }
    lh_size_t pos = 0, used = 0;
    while (pos < property->size)
    {
        lh_size_t length = lh_text_terminated(property->bytes + pos, property->size - pos);
        if (!length || length == 1u || used == capacity)
        {
            return LH_FALSE;
        }
        strings[used++] = (const char *)(property->bytes + pos);
        pos += length;
    }
    *count = used;
    return LH_TRUE;
}
