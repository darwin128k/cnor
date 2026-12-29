#ifndef CNOR_BOOT_FRAMEBUFFER_H
#define CNOR_BOOT_FRAMEBUFFER_H

#include <stdint.h>
#include "cnor/boot/framebuffer/format.h"

struct cnor_framebuffer {
    uint64_t base;
    uint64_t size;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    cnor_pixel_format_t format;
};
typedef struct cnor_framebuffer cnor_framebuffer_t;

#endif
