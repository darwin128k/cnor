/**
 * @file
 * @brief Validated borrowed native module image view.
 */
#ifndef CNOR_MODULE_IMAGE_VIEW_H
#define CNOR_MODULE_IMAGE_VIEW_H
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Normalized pointer-free image metadata and borrowed code bytes.
 */
struct cnor_module_image_view
{
    /**
     * @brief Unique module identifier.
     */
    uint32_t id;
    /**
     * @brief Borrowed encoded dependency words, not native pointers.
     */
    const uint8_t *
        requires;
    /**
     * @brief Number of dependency identifiers.
     */
    size_t requires_count;
    /**
     * @brief Borrowed position-independent executable payload.
     */
    const uint8_t *payload;
    /**
     * @brief Payload size in bytes.
     */
    size_t payload_size;
    /**
     * @brief Start callback offset within payload.
     */
    uint32_t start;
    /**
     * @brief Stop callback offset or absent-stop marker.
     */
    uint32_t stop;
};
/**
 * @brief Alias for a checked native module image.
 */
typedef struct cnor_module_image_view cnor_module_image_view_t;
#endif
