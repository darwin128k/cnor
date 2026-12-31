/**
 * @file
 * @brief Validate page-granular placement, then materialize a static process image.
 */
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/math/ops.h"
#include "cnor/process/load.h"
#include "cnor/elf32.h"
#include "cnor/elf32/layout.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/addr/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Round a validated 32-bit segment end upward to a page boundary.
 * @param[in] segment Decoded valid segment.
 * @param[in] page Page size in bytes, power of two.
 * @return Exclusive page range end.
 */
static lh_u64_t
segment_end(const cnor_elf32_segment_t *segment, lh_u64_t page)
{
    return lh_addr_align_down((lh_u64_t)segment->address + segment->memory_bytes + page - 1u, page);
}

/**
 * @brief Require every page in a proposed interval to be unmapped.
 * @param[in] pages Initialized empty page set.
 * @param[in] base Inclusive aligned start.
 * @param[in] end Exclusive aligned end.
 * @return true if no existing mapping was found.
 */
static lh_bool_t
unmapped(const cnor_process_pages_t *pages, lh_u64_t base, lh_u64_t end)
{
    cnor_virtual_mapping_t mapping;
    for (lh_u64_t at = base; at < end; at += pages->page_bytes)
    {
        if (cnor_virtual_lookup(pages->space, at, &mapping))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Materialize one decoded segment without exposing uninitialized bytes.
 * @param[in,out] pages Initialized exclusive ownership set.
 * @param[in] elf Validated borrowed executable.
 * @param[in] segment Decoded loadable segment.
 * @return true when every covered page is initialized and mapped.
 */
static lh_bool_t
load_segment(cnor_process_pages_t *pages, const cnor_elf32_t *elf,
             const cnor_elf32_segment_t *segment)
{
    lh_u64_t page = pages->page_bytes;
    lh_u64_t base = lh_addr_align_down(segment->address, page);
    lh_u64_t end = segment_end(segment, page);
    lh_u64_t file_end = (lh_u64_t)segment->address + segment->file_bytes;
    for (lh_u64_t at = base; at < end; at += page)
    {
        lh_u64_t first = at > segment->address ? at : segment->address;
        lh_u64_t last = at + page < file_end ? at + page : file_end;
        lh_usize_t count = first < last ? (lh_usize_t)(last - first) : 0;
        lh_usize_t offset = count ? (lh_usize_t)(first - at) : 0;
        const lh_u8_t *source =
            count ? elf->bytes + segment->offset + (lh_usize_t)(first - segment->address) : lh_null;
        if (!cnor_process_pages_add(pages, at, segment->writable, offset, source, count))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

lh_bool_t
cnor_process_load_elf32(cnor_process_pages_t *pages, const lh_u8_t *bytes, lh_usize_t size,
                        const cnor_process_load_config_t *config, cnor_process_image_t *image)
{
    cnor_elf32_t elf;
    if (!pages || pages->count || !pages->page_bytes || !config || !image || !config->native ||
        !config->continuation || !lh_math_is_power_of_two(config->entry_alignment) ||
        !cnor_elf32_open(&elf, bytes, size, config->machine) ||
        !lh_addr_is_aligned(elf.entry, config->entry_alignment) ||
        (lh_u32_t)(lh_uaddr_t)elf.entry != elf.entry || config->user_base >= config->user_end ||
        config->user_end > CNOR_ELF32_ADDRESS_LIMIT || config->stack_base < config->user_base ||
        config->stack_base >= config->user_end || !config->stack_bytes ||
        config->stack_bytes > config->user_end - config->stack_base)
    {
        return lh_bool_false;
    }
    lh_u64_t page = pages->page_bytes;
    unsigned shift = 0;
    for (lh_u64_t size = page; size > 1u; size >>= 1u)
    {
        ++shift;
    }
    lh_u64_t stack_end = config->stack_base + config->stack_bytes;
    if (!lh_addr_is_aligned(config->user_base, page) ||
        !lh_addr_is_aligned(config->user_end, page) ||
        !lh_addr_is_aligned(config->stack_base, page) ||
        !lh_addr_is_aligned(config->stack_bytes, page) ||
        config->stack_base - config->user_base < page || stack_end > LH_UADDR_T_MAX ||
        (config->stack_bytes >> shift) > pages->capacity)
    {
        return lh_bool_false;
    }
    lh_u64_t guard = config->stack_base - page;
    lh_u64_t needed = (config->stack_bytes >> shift);
    lh_u64_t previous_end = config->user_base;
    if (!unmapped(pages, guard, stack_end))
    {
        return lh_bool_false;
    }
    /* Plan every loadable interval before allocating or touching user memory. */
    for (lh_usize_t i = 0; i < elf.count; ++i)
    {
        cnor_elf32_segment_t segment;
        if (!cnor_elf32_segment(&elf, i, &segment))
        {
            continue;
        }
        lh_u64_t base = lh_addr_align_down(segment.address, page);
        lh_u64_t end = segment_end(&segment, page);
        lh_u64_t count = (end - base) >> shift;
        if (lh_addr_align_by_offset(segment.address, page) !=
                lh_addr_align_by_offset(segment.offset, page) ||
            base < previous_end || end > config->user_end || (base < stack_end && guard < end) ||
            count > pages->capacity - needed || !unmapped(pages, base, end))
        {
            return lh_bool_false;
        }
        needed += count;
        previous_end = end;
    }
    for (lh_usize_t i = 0; i < elf.count; ++i)
    {
        cnor_elf32_segment_t segment;
        if (cnor_elf32_segment(&elf, i, &segment) && !load_segment(pages, &elf, &segment))
        {
            (void)cnor_process_pages_release(pages);
            return lh_bool_false;
        }
    }
    for (lh_u64_t at = config->stack_base; at < stack_end; at += page)
    {
        if (!cnor_process_pages_add(pages, at, lh_bool_true, 0, lh_null, 0))
        {
            (void)cnor_process_pages_release(pages);
            return lh_bool_false;
        }
    }
    image->space = pages->space;
    image->native = config->native;
    image->entry = (lh_uaddr_t)elf.entry;
    image->stack = (lh_uaddr_t)stack_end;
    image->context = config->context;
    image->continuation = config->continuation;
    image->interrupt = lh_null;
    image->interrupt_context = lh_null;
    return lh_bool_true;
}
