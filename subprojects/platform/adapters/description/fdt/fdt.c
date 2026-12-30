/**
 * @file
 * @brief Parse and validate bounded big-endian flattened tree blocks.
 */
#include "adapters/description/fdt/fdt.h"
#include "adapters/description/fdt/format.h"
#include "cnor/text.h"
#include "cnor/binary.h"
#include "cnor/math.h"
#include "cnor/memory/bytes.h"
#include "cnor/memory/view.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Decoded structure token with bounded borrowed data.
 */
struct token
{
    /**
     * @brief Native token code.
     */
    cnor_uint32_t kind;
    /**
     * @brief Next token offset.
     */
    cnor_size_t next;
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
static cnor_bool_t
advance(const cnor_fdt_t *view, cnor_size_t *pos, cnor_size_t length)
{
    cnor_size_t aligned;
    if (!cnor_math_align_up_size(length, CNOR_FDT_CELL_BYTES, &aligned) ||
        !cnor_math_range_size(view->structure_size, *pos, aligned) ||
        !cnor_memory_bytes_is_zero(view->structure + *pos + length, aligned - length))
    {
        return CNOR_FALSE;
    }
    *pos += aligned;
    return CNOR_TRUE;
}

/**
 * @brief Decode one token without reading beyond either block.
 * @param[in] view Candidate block bounds.
 * @param[in] pos Structure token offset.
 * @param[out] token Writable decoded token.
 * @return true on successful decoding.
 */
static cnor_bool_t
decode(const cnor_fdt_t *view, cnor_size_t pos, token_t *token)
{
    if (!view || pos % CNOR_FDT_CELL_BYTES)
    {
        return CNOR_FALSE;
    }
    const cnor_uint8_t *cell =
        cnor_memory_view_read(view->structure, view->structure_size, pos, CNOR_FDT_CELL_BYTES);
    if (!cell)
    {
        return CNOR_FALSE;
    }
    token->kind = cnor_binary_read_be32(cell);
    pos += CNOR_FDT_CELL_BYTES;
    token->name = CNOR_NULL;
    token->property.bytes = CNOR_NULL;
    token->property.size = 0;
    switch (token->kind)
    {
    case CNOR_FDT_BEGIN_NODE:
    {
        cnor_size_t length =
            cnor_text_terminated(view->structure + pos, view->structure_size - pos);
        token->name = (const char *)(view->structure + pos);
        if (!length || !advance(view, &pos, length))
        {
            return CNOR_FALSE;
        }
        break;
    }
    case CNOR_FDT_PROP:
    {
        if (view->structure_size - pos < 2u * CNOR_FDT_CELL_BYTES)
        {
            return CNOR_FALSE;
        }
        cnor_uint32_t length = cnor_binary_read_be32(view->structure + pos);
        cnor_uint32_t name = cnor_binary_read_be32(view->structure + pos + CNOR_FDT_CELL_BYTES);
        pos += 2u * CNOR_FDT_CELL_BYTES;
        if (name >= view->strings_size || !view->strings[name] ||
            !cnor_text_terminated(view->strings + name, view->strings_size - name) ||
            length > view->structure_size - pos)
        {
            return CNOR_FALSE;
        }
        token->name = (const char *)(view->strings + name);
        token->property.bytes = view->structure + pos;
        token->property.size = length;
        if (!advance(view, &pos, length))
        {
            return CNOR_FALSE;
        }
        break;
    }
    case CNOR_FDT_END_NODE:
    case CNOR_FDT_NOP:
    case CNOR_FDT_END:
        break;
    default:
        return CNOR_FALSE;
    }
    token->next = pos;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fdt_open(cnor_fdt_t *view, const void *bytes, cnor_size_t size)
{
    const cnor_uint8_t *p = bytes;
    if (!view || !p || size < CNOR_FDT_HEADER_SIZE || cnor_binary_read_be32(p) != CNOR_FDT_MAGIC ||
        cnor_binary_read_be32(p + CNOR_FDT_VERSION_OFFSET) != CNOR_FDT_VERSION ||
        cnor_binary_read_be32(p + CNOR_FDT_COMPAT_OFFSET) != CNOR_FDT_COMPAT_VERSION)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t total = cnor_binary_read_be32(p + CNOR_FDT_TOTAL_OFFSET);
    cnor_uint32_t structure = cnor_binary_read_be32(p + CNOR_FDT_STRUCT_OFFSET);
    cnor_uint32_t strings = cnor_binary_read_be32(p + CNOR_FDT_STRINGS_OFFSET);
    cnor_uint32_t reserve = cnor_binary_read_be32(p + CNOR_FDT_RESERVE_OFFSET);
    cnor_uint32_t structure_size = cnor_binary_read_be32(p + CNOR_FDT_STRUCT_SIZE_OFFSET);
    cnor_uint32_t strings_size = cnor_binary_read_be32(p + CNOR_FDT_STRINGS_SIZE_OFFSET);
    if (total > size || total < CNOR_FDT_HEADER_SIZE || reserve < CNOR_FDT_HEADER_SIZE ||
        reserve % CNOR_FDT_RESERVE_ALIGNMENT || reserve > structure ||
        structure % CNOR_FDT_CELL_BYTES || structure > strings || strings > total ||
        structure_size > strings - structure || structure_size % CNOR_FDT_CELL_BYTES ||
        strings_size > total - strings)
    {
        return CNOR_FALSE;
    }
    cnor_bool_t ended = CNOR_FALSE;
    for (cnor_size_t i = reserve; structure - i >= CNOR_FDT_RESERVE_ENTRY_BYTES;
         i += CNOR_FDT_RESERVE_ENTRY_BYTES)
    {
        if (!(cnor_binary_read_be32(p + i) | cnor_binary_read_be32(p + i + 4u) |
              cnor_binary_read_be32(p + i + 8u) | cnor_binary_read_be32(p + i + 12u)))
        {
            ended = CNOR_TRUE;
            break;
        }
    }
    if (!ended)
    {
        return CNOR_FALSE;
    }
    cnor_fdt_t candidate = {p + structure, structure_size, p + strings, strings_size,
                            CNOR_SIZE_MAX};
    cnor_bool_t child_seen[CNOR_FDT_MAX_DEPTH];
    cnor_size_t depth = 0, pos = 0;
    token_t token;
    while (decode(&candidate, pos, &token))
    {
        switch (token.kind)
        {
        case CNOR_FDT_BEGIN_NODE:
            if (depth == CNOR_FDT_MAX_DEPTH)
            {
                return CNOR_FALSE;
            }
            if (!depth)
            {
                if (candidate.root != CNOR_SIZE_MAX || *token.name)
                {
                    return CNOR_FALSE;
                }
                candidate.root = pos;
            }
            else
            {
                if (!*token.name)
                {
                    return CNOR_FALSE;
                }
                for (const char *name = token.name; *name; ++name)
                {
                    if (*name == '/')
                    {
                        return CNOR_FALSE;
                    }
                }
                child_seen[depth - 1u] = CNOR_TRUE;
            }
            child_seen[depth++] = CNOR_FALSE;
            break;
        case CNOR_FDT_PROP:
            if (!depth || child_seen[depth - 1u])
            {
                return CNOR_FALSE;
            }
            break;
        case CNOR_FDT_END_NODE:
            if (!depth)
            {
                return CNOR_FALSE;
            }
            --depth;
            break;
        case CNOR_FDT_END:
            if (depth || candidate.root == CNOR_SIZE_MAX || token.next != candidate.structure_size)
            {
                return CNOR_FALSE;
            }
            *view = candidate;
            return CNOR_TRUE;
        default:
            break;
        }
        pos = token.next;
    }
    return CNOR_FALSE;
}

cnor_size_t
cnor_fdt_child(const cnor_fdt_t *view, cnor_size_t parent, const char *name)
{
    token_t token;
    if (!name || !*name || !decode(view, parent, &token) || token.kind != CNOR_FDT_BEGIN_NODE)
    {
        return CNOR_SIZE_MAX;
    }
    cnor_size_t result = CNOR_SIZE_MAX, depth = 0, pos = token.next;
    while (decode(view, pos, &token))
    {
        if (token.kind == CNOR_FDT_BEGIN_NODE)
        {
            if (!depth && cnor_text_equal(token.name, name))
            {
                if (result != CNOR_SIZE_MAX)
                {
                    return CNOR_SIZE_MAX;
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
    return CNOR_SIZE_MAX;
}

cnor_fdt_result_t
cnor_fdt_property(const cnor_fdt_t *view, cnor_size_t node, const char *name,
                  cnor_fdt_property_t *property)
{
    token_t token;
    if (!property || !name || !*name || !decode(view, node, &token) ||
        token.kind != CNOR_FDT_BEGIN_NODE)
    {
        return CNOR_FDT_INVALID;
    }
    cnor_bool_t found = CNOR_FALSE;
    cnor_fdt_property_t value;
    cnor_size_t pos = token.next;
    while (decode(view, pos, &token))
    {
        if (token.kind == CNOR_FDT_PROP && cnor_text_equal(token.name, name))
        {
            if (found)
            {
                return CNOR_FDT_INVALID;
            }
            found = CNOR_TRUE;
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

cnor_bool_t
cnor_fdt_cell(const cnor_fdt_property_t *property, cnor_size_t index, cnor_uint32_t *cell)
{
    if (!property || !property->bytes || !cell || property->size % CNOR_FDT_CELL_BYTES ||
        index >= property->size / CNOR_FDT_CELL_BYTES)
    {
        return CNOR_FALSE;
    }
    *cell = cnor_binary_read_be32(property->bytes + index * CNOR_FDT_CELL_BYTES);
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fdt_strings(const cnor_fdt_property_t *property, const char **strings, cnor_size_t capacity,
                 cnor_size_t *count)
{
    if (!property || !property->bytes || !property->size || !strings || !capacity || !count)
    {
        return CNOR_FALSE;
    }
    cnor_size_t pos = 0, used = 0;
    while (pos < property->size)
    {
        cnor_size_t length = cnor_text_terminated(property->bytes + pos, property->size - pos);
        if (!length || length == 1u || used == capacity)
        {
            return CNOR_FALSE;
        }
        strings[used++] = (const char *)(property->bytes + pos);
        pos += length;
    }
    *count = used;
    return CNOR_TRUE;
}
