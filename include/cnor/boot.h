#ifndef CNOR_BOOT_H
#define CNOR_BOOT_H

#include <stddef.h>
#include <stdint.h>

#define CNOR_BOOT_VERSION 1u

enum cnor_memory_kind {
    CNOR_MEMORY_AVAILABLE = 1,
    CNOR_MEMORY_RESERVED,
    CNOR_MEMORY_DEVICE
};

struct cnor_memory_range {
    uint64_t base;
    uint64_t size;
    enum cnor_memory_kind kind;
};

enum cnor_pixel_format {
    CNOR_PIXEL_RGBX8888 = 1,
    CNOR_PIXEL_BGRX8888,
    CNOR_PIXEL_RGB565
};

struct cnor_framebuffer {
    uint64_t base;
    uint64_t size;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    enum cnor_pixel_format format;
};

/* Native C handoff, not a serialized disk or firmware ABI.
 * The adapter owns the data and keeps it alive until kernel shutdown.
 * An absent framebuffer is valid. Ranges must be sorted and disjoint. */
struct cnor_boot_info {
    uint32_t version;
    const struct cnor_memory_range *memory;
    size_t memory_count;
    const struct cnor_framebuffer *framebuffer;
};

int cnor_boot_validate(const struct cnor_boot_info *info);

#endif
