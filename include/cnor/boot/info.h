#ifndef CNOR_BOOT_INFO_H
#define CNOR_BOOT_INFO_H

#include <stddef.h>
#include "cnor/boot/memory/range.h"
#include "cnor/boot/framebuffer.h"

#define CNOR_BOOT_VERSION 1u

/* Native C handoff, not a serialized disk or firmware ABI.
 * The adapter owns the data and keeps it alive until kernel shutdown.
 * An absent framebuffer is valid. Ranges must be sorted and disjoint. */
struct cnor_boot_info {
    uint32_t version;
    const cnor_memory_range_t *memory;
    size_t memory_count;
    const cnor_framebuffer_t *framebuffer;
};
typedef struct cnor_boot_info cnor_boot_info_t;

#endif
