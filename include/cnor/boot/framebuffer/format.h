#ifndef CNOR_BOOT_FRAMEBUFFER_FORMAT_H
#define CNOR_BOOT_FRAMEBUFFER_FORMAT_H

enum cnor_pixel_format {
    CNOR_PIXEL_RGBX8888 = 1,
    CNOR_PIXEL_BGRX8888,
    CNOR_PIXEL_RGB565
};
typedef enum cnor_pixel_format cnor_pixel_format_t;

#endif
