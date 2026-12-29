/**
 * @file
 * @brief Validate page-granular placement, then materialize a static process image.
 */
#include "cnor/process/load.h"
#include "cnor/elf32.h"
#include "cnor/elf32/layout.h"

/**
 * @brief Round a validated 32-bit segment end upward to a page boundary.
 * @param[in] segment Decoded valid segment.
 * @param[in] page Page size in bytes, power of two.
 * @return Exclusive page range end.
 */
static uint64_t
segment_end(const cnor_elf32_segment_t *segment, uint64_t page)
{
    return ((uint64_t)segment->address + segment->memory_bytes + page - 1u) & ~(page - 1u);
}

/**
 * @brief Require every page in a proposed interval to be unmapped.
 * @param[in] pages Initialized empty page set.
 * @param[in] base Inclusive aligned start.
 * @param[in] end Exclusive aligned end.
 * @return true if no existing mapping was found.
 */
static bool
unmapped(const cnor_process_pages_t *pages, uint64_t base, uint64_t end)
{
    cnor_virtual_mapping_t mapping;
    for (uint64_t at = base; at < end; at += pages->page_bytes)
    {
        if (cnor_virtual_lookup(pages->space, at, &mapping))
        {
            return false;
        }
    }
    return true;
}

/**
 * @brief Materialize one decoded segment without exposing uninitialized bytes.
 * @param[in,out] pages Initialized exclusive ownership set.
 * @param[in] elf Validated borrowed executable.
 * @param[in] segment Decoded loadable segment.
 * @return true when every covered page is initialized and mapped.
 */
static bool
load_segment(cnor_process_pages_t *pages, const cnor_elf32_t *elf,
             const cnor_elf32_segment_t *segment)
{
    uint64_t page = pages->page_bytes;
    uint64_t base = segment->address & ~(page - 1u);
    uint64_t end = segment_end(segment, page);
    uint64_t file_end = (uint64_t)segment->address + segment->file_bytes;
    for (uint64_t at = base; at < end; at += page)
    {
        uint64_t first = at > segment->address ? at : segment->address;
        uint64_t last = at + page < file_end ? at + page : file_end;
        size_t count = first < last ? (size_t)(last - first) : 0;
        size_t offset = count ? (size_t)(first - at) : 0;
        const uint8_t *source =
            count ? elf->bytes + segment->offset + (size_t)(first - segment->address) : NULL;
        if (!cnor_process_pages_add(pages, at, segment->writable, offset, source, count))
        {
            return false;
        }
    }
    return true;
}

bool
cnor_process_load_elf32(cnor_process_pages_t *pages, const uint8_t *bytes, size_t size,
                        const cnor_process_load_config_t *config, cnor_process_image_t *image)
{
    cnor_elf32_t elf;
    if (!pages || pages->count || !pages->page_bytes || !config || !image || !config->native ||
        !config->continuation || !config->entry_alignment ||
        (config->entry_alignment & (config->entry_alignment - 1u)) ||
        !cnor_elf32_open(&elf, bytes, size, config->machine) ||
        (elf.entry & (config->entry_alignment - 1u)) ||
        (uint32_t)(uintptr_t)elf.entry != elf.entry || config->user_base >= config->user_end ||
        config->user_end > CNOR_ELF32_ADDRESS_LIMIT || config->stack_base < config->user_base ||
        config->stack_base >= config->user_end || !config->stack_bytes ||
        config->stack_bytes > config->user_end - config->stack_base)
    {
        return false;
    }
    uint64_t page = pages->page_bytes;
    uint64_t mask = page - 1u;
    unsigned shift = 0;
    for (uint64_t size = page; size > 1u; size >>= 1u)
    {
        ++shift;
    }
    uint64_t stack_end = config->stack_base + config->stack_bytes;
    if ((config->user_base & mask) || (config->user_end & mask) || (config->stack_base & mask) ||
        (config->stack_bytes & mask) || config->stack_base - config->user_base < page ||
        stack_end > UINTPTR_MAX || (config->stack_bytes >> shift) > pages->capacity)
    {
        return false;
    }
    uint64_t guard = config->stack_base - page;
    uint64_t needed = (config->stack_bytes >> shift);
    uint64_t previous_end = config->user_base;
    if (!unmapped(pages, guard, stack_end))
    {
        return false;
    }
    /* Plan every loadable interval before allocating or touching user memory. */
    for (size_t i = 0; i < elf.count; ++i)
    {
        cnor_elf32_segment_t segment;
        if (!cnor_elf32_segment(&elf, i, &segment))
        {
            continue;
        }
        uint64_t base = segment.address & ~(page - 1u);
        uint64_t end = segment_end(&segment, page);
        uint64_t count = (end - base) >> shift;
        if ((segment.address & mask) != (segment.offset & mask) || base < previous_end ||
            end > config->user_end || (base < stack_end && guard < end) ||
            count > pages->capacity - needed || !unmapped(pages, base, end))
        {
            return false;
        }
        needed += count;
        previous_end = end;
    }
    for (size_t i = 0; i < elf.count; ++i)
    {
        cnor_elf32_segment_t segment;
        if (cnor_elf32_segment(&elf, i, &segment) && !load_segment(pages, &elf, &segment))
        {
            (void)cnor_process_pages_release(pages);
            return false;
        }
    }
    for (uint64_t at = config->stack_base; at < stack_end; at += page)
    {
        if (!cnor_process_pages_add(pages, at, true, 0, NULL, 0))
        {
            (void)cnor_process_pages_release(pages);
            return false;
        }
    }
    image->space = pages->space;
    image->native = config->native;
    image->entry = (uintptr_t)elf.entry;
    image->stack = (uintptr_t)stack_end;
    image->context = config->context;
    image->continuation = config->continuation;
    image->interrupt = NULL;
    image->interrupt_context = NULL;
    return true;
}
