/**
 * @file
 * @brief Borrowed authenticated native image and signing identity.
 */
#ifndef CNOR_MODULE_IMAGE_SIGNED_VIEW_H
#define CNOR_MODULE_IMAGE_SIGNED_VIEW_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Authenticated view valid only while the original buffer remains immutable.
 */
struct cnor_module_signed_view
{
    /**
     * @brief Inner native image bytes.
     */
    const cnor_uint8_t *bytes;
    /**
     * @brief Exact inner image length in bytes.
     */
    cnor_size_t size;
    /**
     * @brief Authenticated algorithm identity.
     */
    cnor_uint32_t algorithm;
    /**
     * @brief Authenticated key identity.
     */
    cnor_uint32_t key;
};
/**
 * @brief Alias for one authenticated view.
 */
typedef struct cnor_module_signed_view cnor_module_signed_view_t;

#endif /* CNOR_MODULE_IMAGE_SIGNED_VIEW_H */
