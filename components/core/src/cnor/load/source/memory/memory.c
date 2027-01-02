/**
 * @file memory.c
 * @brief Read complete named memory images through the neutral source contract.
 */
#include "cnor/load/source/memory.h"
#include "lh/core/memory/std.h"
#include "lh/core/memory/view.h"
#include "lh/core/null.h"
#include "lh/core/size/limits.h"
#include "lh/core/util/str/ptr.h"

/**
 * @brief Read a complete image without changing its backing memory.
 * @param[in,out] context Initialized stable memory source.
 * @param[in] locator Nonempty case-sensitive name.
 * @param[out] bytes Disjoint writable scratch.
 * @param[in] capacity Scratch size in bytes.
 * @param[out] size Exact bytes on success, unchanged on failure.
 * @return true only after a complete bounded copy.
 */
static lh_bool_t
read_image(void *context, const char *locator, lh_u8_t *bytes, lh_usize_t capacity,
           lh_usize_t *size)
{
    const cnor_load_source_memory_t *memory = context;
    const lh_memory_view_t destination = {bytes, capacity};
    if (!memory || !locator || !*locator || !capacity || !size ||
        !lh_memory_view_is_valid(&destination))
    {
        return lh_bool_false;
    }
    const lh_memory_view_t catalog = {memory, sizeof(*memory)};
    const lh_memory_view_t table = {memory->entries, memory->count * sizeof(*memory->entries)};
    if (lh_memory_view_overlaps(&destination, &catalog) ||
        (memory->count && lh_memory_view_overlaps(&destination, &table)))
    {
        return lh_bool_false;
    }
    const cnor_load_source_memory_entry_t *selected = lh_null;
    for (lh_usize_t i = 0; i < memory->count; ++i)
    {
        const cnor_load_source_memory_entry_t *entry = &memory->entries[i];
        const lh_memory_view_t image = {entry->bytes, entry->size};
        if (lh_memory_view_overlaps(&destination, &image))
        {
            return lh_bool_false;
        }
        if (lh_str_ptr_equals(entry->locator, locator, lh_bool_false))
        {
            selected = entry;
        }
    }
    if (!selected || selected->size > capacity)
    {
        return lh_bool_false;
    }
    lh_memory_std_copy(bytes, selected->bytes, selected->size);
    *size = selected->size;
    return lh_bool_true;
}

lh_bool_t
cnor_load_source_memory_init(cnor_load_source_memory_t *memory,
                             const cnor_load_source_memory_entry_t *entries, lh_usize_t count)
{
    if (!memory || count > LH_USIZE_T_MAX / sizeof(*entries))
    {
        return lh_bool_false;
    }
    const lh_memory_view_t table = {entries, count * sizeof(*entries)};
    const lh_memory_view_t catalog = {memory, sizeof(*memory)};
    if (!lh_memory_view_is_valid(&table) || !lh_memory_view_is_valid(&catalog) ||
        (count && lh_memory_view_overlaps(&catalog, &table)))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const cnor_load_source_memory_entry_t *entry = &entries[i];
        const lh_memory_view_t image = {entry->bytes, entry->size};
        if (!entry->locator || !*entry->locator || !entry->size ||
            !lh_memory_view_is_valid(&image) || lh_memory_view_overlaps(&catalog, &image))
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (lh_str_ptr_equals(entry->locator, entries[j].locator, lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    memory->source.read = read_image;
    memory->source.context = memory;
    memory->entries = entries;
    memory->count = count;
    return lh_bool_true;
}
