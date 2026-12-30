/**
 * @file
 * @brief Bounded solid RGB565 fill through the portable display contract.
 */
#include "cnor/user/device/display.h"
#include "cnor/user/device/abi.h"
#include "cnor/display.h"
#include "cnor/binary.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

cnor_syscall_result_t
cnor_user_device_fill(void *context, const void *provider, cnor_uint32_t argument)
{
    cnor_user_device_display_t *binding = context;
    const cnor_display_t *display = provider;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    cnor_uint8_t wire[CNOR_USER_FILL_WORDS * CNOR_USER_FILL_WORD_BYTES];
    if (!binding || !binding->scratch || !display || display->mode.format != CNOR_PIXEL_RGB565 ||
        !cnor_user_memory_read(binding->pages, binding->read, binding->context, argument, wire,
                               sizeof(wire)))
    {
        return result;
    }
    cnor_display_region_t region = {cnor_binary_read_le32(wire),
                                    cnor_binary_read_le32(wire + CNOR_USER_FILL_WORD_BYTES),
                                    cnor_binary_read_le32(wire + 2u * CNOR_USER_FILL_WORD_BYTES),
                                    cnor_binary_read_le32(wire + 3u * CNOR_USER_FILL_WORD_BYTES)};
    cnor_uint32_t color = cnor_binary_read_le32(wire + 4u * CNOR_USER_FILL_WORD_BYTES);
    if (!region.width || !region.height || region.x >= display->mode.width ||
        region.y >= display->mode.height || region.width > display->mode.width - region.x ||
        region.height > display->mode.height - region.y || color > CNOR_USER_FILL_COLOR_MAX ||
        region.width > binding->capacity / CNOR_PIXEL_RGB565_BYTES)
    {
        return result;
    }
    cnor_size_t stride = (cnor_size_t)region.width * CNOR_PIXEL_RGB565_BYTES;
    if (region.height > binding->capacity / stride)
    {
        return result;
    }
    cnor_size_t size = stride * region.height;
    for (cnor_size_t i = 0; i < size; i += CNOR_PIXEL_RGB565_BYTES)
    {
        binding->scratch[i] = (cnor_uint8_t)color;
        binding->scratch[i + 1u] = (cnor_uint8_t)(color >> 8u);
    }
    cnor_display_image_t image = {binding->scratch, size, stride, CNOR_PIXEL_RGB565};
    if (cnor_display_present(display, &region, &image))
    {
        result.status = CNOR_SYSCALL_OK;
    }
    return result;
}
