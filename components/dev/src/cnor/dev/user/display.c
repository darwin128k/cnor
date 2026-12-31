/**
 * @file
 * @brief Bounded solid RGB565 fill through the portable display contract.
 */
#include "cnor/dev/user/display.h"
#include "cnor/dev/user/abi.h"
#include "cnor/dev/display.h"
#include "lh/bit/endian.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

cnor_syscall_result_t
cnor_dev_user_fill(void *context, const void *provider, lh_uint32_t argument)
{
    cnor_dev_user_display_t *binding = context;
    const cnor_dev_display_t *display = provider;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    lh_uint8_t wire[CNOR_DEV_USER_FILL_WORDS * CNOR_DEV_USER_FILL_WORD_BYTES];
    if (!binding || !binding->scratch || !display || display->mode.format != LH_DRAW_PIXEL_RGB565 ||
        !cnor_user_memory_read(binding->pages, binding->read, binding->context, argument, wire,
                               sizeof(wire)))
    {
        return result;
    }
    cnor_dev_display_region_t region = {
        lh_bit_endian_read_le32(wire),
        lh_bit_endian_read_le32(wire + CNOR_DEV_USER_FILL_WORD_BYTES),
        lh_bit_endian_read_le32(wire + 2u * CNOR_DEV_USER_FILL_WORD_BYTES),
        lh_bit_endian_read_le32(wire + 3u * CNOR_DEV_USER_FILL_WORD_BYTES)};
    lh_uint32_t color = lh_bit_endian_read_le32(wire + 4u * CNOR_DEV_USER_FILL_WORD_BYTES);
    if (!region.width || !region.height || region.x >= display->mode.width ||
        region.y >= display->mode.height || region.width > display->mode.width - region.x ||
        region.height > display->mode.height - region.y || color > CNOR_DEV_USER_FILL_COLOR_MAX ||
        region.width > binding->capacity / LH_DRAW_PIXEL_RGB565_BYTES)
    {
        return result;
    }
    lh_size_t stride = (lh_size_t)region.width * LH_DRAW_PIXEL_RGB565_BYTES;
    if (region.height > binding->capacity / stride)
    {
        return result;
    }
    lh_size_t size = stride * region.height;
    for (lh_size_t i = 0; i < size; i += LH_DRAW_PIXEL_RGB565_BYTES)
    {
        binding->scratch[i] = (lh_uint8_t)color;
        binding->scratch[i + 1u] = (lh_uint8_t)(color >> 8u);
    }
    cnor_dev_display_image_t image = {binding->scratch, size, stride, LH_DRAW_PIXEL_RGB565};
    if (cnor_dev_display_present(display, &region, &image))
    {
        result.status = CNOR_SYSCALL_OK;
    }
    return result;
}
