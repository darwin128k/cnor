/**
 * @file
 * @brief Preflight each caller-owned user page before copying user bytes.
 */
#include "cnor/user/memory.h"

bool
cnor_user_memory_read(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                      uint32_t address, uint8_t *destination, size_t size)
{
    if (!pages || !pages->page_bytes || !read || !destination || !size ||
        size - 1u > UINT32_MAX - address)
    {
        return false;
    }
    uint64_t cursor = address;
    uint64_t end = cursor + size - 1u;
    for (;;)
    {
        if (!cnor_process_pages_owns(pages, cursor))
        {
            return false;
        }
        uint64_t next = (cursor & ~((uint64_t)pages->page_bytes - 1u)) + pages->page_bytes;
        if (next > end)
        {
            break;
        }
        cursor = next;
    }
    return read(context, address, destination, size);
}
