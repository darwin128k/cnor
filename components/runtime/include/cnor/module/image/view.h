/**
 * @file
 * @brief Validated borrowed native module image view.
 */
#ifndef CNOR_MODULE_IMAGE_VIEW_H
#define CNOR_MODULE_IMAGE_VIEW_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Normalized pointer-free image metadata and borrowed code bytes.
 */
struct cnor_module_image_view
{
    /**
     * @brief Unique module identifier.
     */
    lh_uint32_t id;
    /**
     * @brief Validated wire-format version.
     */
    lh_uint32_t format;
    /**
     * @brief Borrowed encoded capability declarations, imports then exports.
     */
    const lh_uint8_t *capabilities;
    /**
     * @brief Count of required capability records.
     */
    lh_size_t import_count;
    /**
     * @brief Count of advertised capability records.
     */
    lh_size_t export_count;
    /**
     * @brief Borrowed encoded dependency words, not native pointers.
     */
    const lh_uint8_t *
        requires;
    /**
     * @brief Number of dependency identifiers.
     */
    lh_size_t requires_count;
    /**
     * @brief Borrowed position-independent executable payload.
     */
    const lh_uint8_t *payload;
    /**
     * @brief Payload size in bytes.
     */
    lh_size_t payload_size;
    /**
     * @brief Start callback offset within payload.
     */
    lh_uint32_t start;
    /**
     * @brief Stop callback offset or absent-stop marker.
     */
    lh_uint32_t stop;
};
/**
 * @brief Alias for a checked native module image.
 */
typedef struct cnor_module_image_view cnor_module_image_view_t;

#endif /* CNOR_MODULE_IMAGE_VIEW_H */
