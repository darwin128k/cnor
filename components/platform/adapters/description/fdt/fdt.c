/**
 * @file
 * @brief Parse and validate bounded big-endian flattened tree blocks.
 */
#include "adapters/description/fdt/fdt.h"
#include "adapters/description/fdt/format.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/bit/endian.h"
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/util/interval.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Decoded structure token with bounded borrowed data.
 */
struct token
{
    /**
     * @brief Native token code.
     */
    lh_u32_t kind;
    /**
     * @brief Next token offset.
     */
    lh_usize_t next;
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
advance(const cnor_fdt_t *view, lh_usize_t *pos, lh_usize_t length)
{
    if (length > LH_USIZE_T_MAX - (CNOR_FDT_CELL_BYTES - 1u))
    {
        return lh_bool_false;
    }
    lh_usize_t aligned = lh_addr_align_up(length, (lh_usize_t)CNOR_FDT_CELL_BYTES);
    if (!lh_interval_ropen_contains_range_by_size(0u, view->structure_size, *pos, aligned) ||
        lh_str_ptr_find_not_of_chars((const char *)(view->structure + *pos + length),
                                     aligned - length, "", 1u))
    {
        return lh_bool_false;
    }
    *pos += aligned;
    return lh_bool_true;
}

/**
 * @brief Decode one token without reading beyond either block.
 * @param[in] view Candidate block bounds.
 * @param[in] pos Structure token offset.
 * @param[out] token Writable decoded token.
 * @return true on successful decoding.
 */
static lh_bool_t
decode(const cnor_fdt_t *view, lh_usize_t pos, token_t *token)
{
    if (!view || pos % CNOR_FDT_CELL_BYTES)
    {
        return lh_bool_false;
    }
    if (!view->structure || !lh_interval_ropen_contains_range_by_size(0u, view->structure_size, pos,
                                                                      CNOR_FDT_CELL_BYTES))
    {
        return lh_bool_false;
    }
    token->kind = lh_bit_unpack_be32(view->structure + pos);
    pos += CNOR_FDT_CELL_BYTES;
    token->name = lh_null;
    token->property.bytes = lh_null;
    token->property.size = 0;
    switch (token->kind)
    {
    case CNOR_FDT_BEGIN_NODE:
    {
        const char *name = (const char *)(view->structure + pos);
        const char *end =
            lh_str_ptr_find_of_null_terminator_by_size(name, view->structure_size - pos);
        token->name = name;
        if (!end || !advance(view, &pos, (lh_usize_t)(end - name) + 1u))
        {
            return lh_bool_false;
        }
        break;
    }
    case CNOR_FDT_PROP:
    {
        if (view->structure_size - pos < 2u * CNOR_FDT_CELL_BYTES)
        {
            return lh_bool_false;
        }
        lh_u32_t length = lh_bit_unpack_be32(view->structure + pos);
        lh_u32_t name = lh_bit_unpack_be32(view->structure + pos + CNOR_FDT_CELL_BYTES);
        pos += 2u * CNOR_FDT_CELL_BYTES;
        if (name >= view->strings_size || !view->strings[name] ||
            !lh_str_ptr_find_of_null_terminator_by_size((const char *)(view->strings + name),
                                                        view->strings_size - name) ||
            length > view->structure_size - pos)
        {
            return lh_bool_false;
        }
        token->name = (const char *)(view->strings + name);
        token->property.bytes = view->structure + pos;
        token->property.size = length;
        if (!advance(view, &pos, length))
        {
            return lh_bool_false;
        }
        break;
    }
    case CNOR_FDT_END_NODE:
    case CNOR_FDT_NOP:
    case CNOR_FDT_END:
        break;
    default:
        return lh_bool_false;
    }
    token->next = pos;
    return lh_bool_true;
}

lh_bool_t
cnor_fdt_open(cnor_fdt_t *view, const void *bytes, lh_usize_t size)
{
    const lh_u8_t *p = bytes;
    if (!view || !p || size < CNOR_FDT_HEADER_SIZE || lh_bit_unpack_be32(p) != CNOR_FDT_MAGIC ||
        lh_bit_unpack_be32(p + CNOR_FDT_VERSION_OFFSET) != CNOR_FDT_VERSION ||
        lh_bit_unpack_be32(p + CNOR_FDT_COMPAT_OFFSET) != CNOR_FDT_COMPAT_VERSION)
    {
        return lh_bool_false;
    }
    lh_u32_t total = lh_bit_unpack_be32(p + CNOR_FDT_TOTAL_OFFSET);
    lh_u32_t structure = lh_bit_unpack_be32(p + CNOR_FDT_STRUCT_OFFSET);
    lh_u32_t strings = lh_bit_unpack_be32(p + CNOR_FDT_STRINGS_OFFSET);
    lh_u32_t reserve = lh_bit_unpack_be32(p + CNOR_FDT_RESERVE_OFFSET);
    lh_u32_t structure_size = lh_bit_unpack_be32(p + CNOR_FDT_STRUCT_SIZE_OFFSET);
    lh_u32_t strings_size = lh_bit_unpack_be32(p + CNOR_FDT_STRINGS_SIZE_OFFSET);
    if (total > size || total < CNOR_FDT_HEADER_SIZE || reserve < CNOR_FDT_HEADER_SIZE ||
        reserve % CNOR_FDT_RESERVE_ALIGNMENT || reserve > structure ||
        structure % CNOR_FDT_CELL_BYTES || structure > strings || strings > total ||
        structure_size > strings - structure || structure_size % CNOR_FDT_CELL_BYTES ||
        strings_size > total - strings)
    {
        return lh_bool_false;
    }
    lh_bool_t ended = lh_bool_false;
    for (lh_usize_t i = reserve; structure - i >= CNOR_FDT_RESERVE_ENTRY_BYTES;
         i += CNOR_FDT_RESERVE_ENTRY_BYTES)
    {
        if (!(lh_bit_unpack_be32(p + i) | lh_bit_unpack_be32(p + i + 4u) |
              lh_bit_unpack_be32(p + i + 8u) | lh_bit_unpack_be32(p + i + 12u)))
        {
            ended = lh_bool_true;
            break;
        }
    }
    if (!ended)
    {
        return lh_bool_false;
    }
    cnor_fdt_t candidate = {p + structure, structure_size, p + strings, strings_size,
                            LH_USIZE_T_MAX};
    lh_bool_t child_seen[CNOR_FDT_MAX_DEPTH];
    lh_usize_t depth = 0, pos = 0;
    token_t token;
    while (decode(&candidate, pos, &token))
    {
        switch (token.kind)
        {
        case CNOR_FDT_BEGIN_NODE:
            if (depth == CNOR_FDT_MAX_DEPTH)
            {
                return lh_bool_false;
            }
            if (!depth)
            {
                if (candidate.root != LH_USIZE_T_MAX || *token.name)
                {
                    return lh_bool_false;
                }
                candidate.root = pos;
            }
            else
            {
                if (!*token.name)
                {
                    return lh_bool_false;
                }
                for (const char *name = token.name; *name; ++name)
                {
                    if (*name == '/')
                    {
                        return lh_bool_false;
                    }
                }
                child_seen[depth - 1u] = lh_bool_true;
            }
            child_seen[depth++] = lh_bool_false;
            break;
        case CNOR_FDT_PROP:
            if (!depth || child_seen[depth - 1u])
            {
                return lh_bool_false;
            }
            break;
        case CNOR_FDT_END_NODE:
            if (!depth)
            {
                return lh_bool_false;
            }
            --depth;
            break;
        case CNOR_FDT_END:
            if (depth || candidate.root == LH_USIZE_T_MAX || token.next != candidate.structure_size)
            {
                return lh_bool_false;
            }
            *view = candidate;
            return lh_bool_true;
        default:
            break;
        }
        pos = token.next;
    }
    return lh_bool_false;
}

lh_usize_t
cnor_fdt_child(const cnor_fdt_t *view, lh_usize_t parent, const char *name)
{
    token_t token;
    if (!name || !*name || !decode(view, parent, &token) || token.kind != CNOR_FDT_BEGIN_NODE)
    {
        return LH_USIZE_T_MAX;
    }
    lh_usize_t result = LH_USIZE_T_MAX, depth = 0, pos = token.next;
    while (decode(view, pos, &token))
    {
        if (token.kind == CNOR_FDT_BEGIN_NODE)
        {
            if (!depth && lh_str_ptr_equals(token.name, name, lh_bool_false))
            {
                if (result != LH_USIZE_T_MAX)
                {
                    return LH_USIZE_T_MAX;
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
    return LH_USIZE_T_MAX;
}

cnor_fdt_result_t
cnor_fdt_property(const cnor_fdt_t *view, lh_usize_t node, const char *name,
                  cnor_fdt_property_t *property)
{
    token_t token;
    if (!property || !name || !*name || !decode(view, node, &token) ||
        token.kind != CNOR_FDT_BEGIN_NODE)
    {
        return CNOR_FDT_INVALID;
    }
    lh_bool_t found = lh_bool_false;
    cnor_fdt_property_t value;
    lh_usize_t pos = token.next;
    while (decode(view, pos, &token))
    {
        if (token.kind == CNOR_FDT_PROP && lh_str_ptr_equals(token.name, name, lh_bool_false))
        {
            if (found)
            {
                return CNOR_FDT_INVALID;
            }
            found = lh_bool_true;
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
cnor_fdt_cell(const cnor_fdt_property_t *property, lh_usize_t index, lh_u32_t *cell)
{
    if (!property || !property->bytes || !cell || property->size % CNOR_FDT_CELL_BYTES ||
        index >= property->size / CNOR_FDT_CELL_BYTES)
    {
        return lh_bool_false;
    }
    *cell = lh_bit_unpack_be32(property->bytes + index * CNOR_FDT_CELL_BYTES);
    return lh_bool_true;
}

lh_bool_t
cnor_fdt_strings(const cnor_fdt_property_t *property, const char **strings, lh_usize_t capacity,
                 lh_usize_t *count)
{
    if (!property || !property->bytes || !property->size || !strings || !capacity || !count)
    {
        return lh_bool_false;
    }
    lh_usize_t pos = 0, used = 0;
    while (pos < property->size)
    {
        const char *string = (const char *)(property->bytes + pos);
        const char *end = lh_str_ptr_find_of_null_terminator_by_size(string, property->size - pos);
        if (!end || end == string || used == capacity)
        {
            return lh_bool_false;
        }
        strings[used++] = string;
        pos += (lh_usize_t)(end - string) + 1u;
    }
    *count = used;
    return lh_bool_true;
}
