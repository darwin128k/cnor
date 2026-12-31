/**
 * @file
 * @brief Validated borrowed native module image view.
 */
#ifndef CNOR_MODULE_IMAGE_VIEW_H
#define CNOR_MODULE_IMAGE_VIEW_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Normalized pointer-free image metadata and borrowed code bytes.
 */
struct cnor_module_image_view
{
    /**
     * @brief Unique module identifier.
     */
    cnor_uint32_t id;
    /**
     * @brief Validated wire-format version.
     */
    cnor_uint32_t format;
    /**
     * @brief Borrowed encoded capability declarations, imports then exports.
     */
    const cnor_uint8_t *capabilities;
    /**
     * @brief Count of required capability records.
     */
    cnor_size_t import_count;
    /**
     * @brief Count of advertised capability records.
     */
    cnor_size_t export_count;
    /**
     * @brief Borrowed encoded dependency words, not native pointers.
     */
    const cnor_uint8_t *
        requires;
    /**
     * @brief Number of dependency identifiers.
     */
    cnor_size_t requires_count;
    /**
     * @brief Borrowed position-independent executable payload.
     */
    const cnor_uint8_t *payload;
    /**
     * @brief Payload size in bytes.
     */
    cnor_size_t payload_size;
    /**
     * @brief Start callback offset within payload.
     */
    cnor_uint32_t start;
    /**
     * @brief Stop callback offset or absent-stop marker.
     */
    cnor_uint32_t stop;
};
/**
 * @brief Alias for a checked native module image.
 */
typedef struct cnor_module_image_view cnor_module_image_view_t;

#endif /* CNOR_MODULE_IMAGE_VIEW_H */
