/**
 * @file
 * @brief Strict pointer-free module header and dependency decoding.
 */
#include "cnor/module/image/parse.h"
#include "cnor/module/image/format.h"
#include "cnor/module/descriptor.h"

/**
 * @brief Decode an unaligned little-endian word.
 * @param[in] data Four readable bytes.
 * @return Decoded word.
 */
static uint32_t
word(const uint8_t *data)
{
    uint32_t value = 0;
    for (unsigned i = 0; i < sizeof(value); ++i)
    {
        value |= (uint32_t)data[i] << (i * CNOR_MODULE_IMAGE_BYTE_SHIFT);
    }
    return value;
}

uint32_t
cnor_module_image_requirement(const cnor_module_image_view_t *view, size_t index)
{
    return view && index < view->requires_count ? word(view->requires + index * sizeof(uint32_t))
                                                : 0;
}

bool
cnor_module_image_parse(const uint8_t *bytes, size_t size, uint32_t machine, uint32_t alignment,
                        cnor_module_image_view_t *view)
{
    if (!bytes || !view || size < CNOR_MODULE_IMAGE_HEADER_BYTES || !machine || !alignment ||
        (alignment & (alignment - 1u)) || word(bytes) != CNOR_MODULE_IMAGE_MAGIC ||
        word(bytes + CNOR_MODULE_IMAGE_FORMAT_OFFSET) != CNOR_MODULE_IMAGE_FORMAT ||
        word(bytes + CNOR_MODULE_IMAGE_ABI_OFFSET) != CNOR_MODULE_VERSION ||
        word(bytes + CNOR_MODULE_IMAGE_MACHINE_OFFSET) != machine)
    {
        return false;
    }
    uint32_t id = word(bytes + CNOR_MODULE_IMAGE_ID_OFFSET);
    uint32_t count = word(bytes + CNOR_MODULE_IMAGE_REQUIRES_OFFSET);
    uint32_t length = word(bytes + CNOR_MODULE_IMAGE_PAYLOAD_OFFSET);
    uint32_t start = word(bytes + CNOR_MODULE_IMAGE_START_OFFSET);
    uint32_t stop = word(bytes + CNOR_MODULE_IMAGE_STOP_OFFSET);
    if (!id || count > CNOR_MODULE_IMAGE_MAX_REQUIRES ||
        count > (size - CNOR_MODULE_IMAGE_HEADER_BYTES) / sizeof(uint32_t))
    {
        return false;
    }
    size_t head = CNOR_MODULE_IMAGE_HEADER_BYTES + count * sizeof(uint32_t);
    if (!length || length != size - head || start >= length || (start & (alignment - 1u)) ||
        (stop != CNOR_MODULE_IMAGE_NO_STOP &&
         (stop >= length || (stop & (alignment - 1u)) || stop == start)))
    {
        return false;
    }
    const uint8_t *
        requires
    = bytes + CNOR_MODULE_IMAGE_HEADER_BYTES;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t required = word(requires + i * sizeof(uint32_t));
        if (!required || required == id)
        {
            return false;
        }
        for (uint32_t j = 0; j < i; ++j)
        {
            if (word(requires + j * sizeof(uint32_t)) == required)
            {
                return false;
            }
        }
    }
    view->id = id;
    view->
        requires
    =
        requires;
    view->requires_count = count;
    view->payload = bytes + head;
    view->payload_size = length;
    view->start = start;
    view->stop = stop;
    return true;
}
