/**
 * @file
 * @brief Validate signed envelope lengths and authenticate before native staging.
 */
#include "cnor/module/image/signed.h"
#include "cnor/module/image/signed/format.h"

/**
 * @brief Decode an unaligned little-endian envelope word.
 * @param[in] bytes Four readable bytes.
 * @return Decoded unsigned word.
 */
static uint32_t
word(const uint8_t *bytes)
{
    uint32_t value = 0;
    for (unsigned i = 0; i < sizeof(value); ++i)
    {
        value |= (uint32_t)bytes[i] << (i * CNOR_MODULE_SIGNED_BYTE_SHIFT);
    }
    return value;
}

cnor_status_t
cnor_module_image_authenticate(const uint8_t *bytes, size_t size,
                               const cnor_module_verifier_t *verifier,
                               cnor_module_signed_view_t *view)
{
    if (!verifier || !verifier->verify || !view)
    {
        return CNOR_INVALID;
    }
    if (!bytes || size < CNOR_MODULE_SIGNED_HEADER_BYTES ||
        word(bytes) != CNOR_MODULE_SIGNED_MAGIC ||
        word(bytes + CNOR_MODULE_SIGNED_VERSION_OFFSET) != CNOR_MODULE_SIGNED_VERSION)
    {
        return CNOR_AUTH_FAILED;
    }
    uint32_t algorithm = word(bytes + CNOR_MODULE_SIGNED_ALGORITHM_OFFSET);
    uint32_t key = word(bytes + CNOR_MODULE_SIGNED_KEY_OFFSET);
    uint32_t length = word(bytes + CNOR_MODULE_SIGNED_IMAGE_OFFSET);
    uint32_t signature_size = word(bytes + CNOR_MODULE_SIGNED_SIGNATURE_OFFSET);
    size_t available = size - CNOR_MODULE_SIGNED_HEADER_BYTES;
    if (!algorithm || !key || !length || !signature_size ||
        signature_size > CNOR_MODULE_SIGNED_MAX_SIGNATURE || length > available ||
        signature_size != available - length)
    {
        return CNOR_AUTH_FAILED;
    }
    size_t message_size = CNOR_MODULE_SIGNED_HEADER_BYTES + (size_t)length;
    if (!verifier->verify(verifier->context, algorithm, key, bytes, message_size,
                          bytes + message_size, signature_size))
    {
        return CNOR_AUTH_FAILED;
    }
    view->bytes = bytes + CNOR_MODULE_SIGNED_HEADER_BYTES;
    view->size = length;
    view->algorithm = algorithm;
    view->key = key;
    return CNOR_OK;
}

cnor_status_t
cnor_module_image_load_signed(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                              const uint8_t *bytes, size_t size,
                              const cnor_module_image_backend_t *backend, void *context,
                              const cnor_module_bindings_t *bindings,
                              const cnor_module_verifier_t *verifier)
{
    if (!image || image->prepared || image->self || image->entry.owner || !runtime || !backend ||
        !verifier || !verifier->verify)
    {
        return CNOR_INVALID;
    }
    cnor_module_signed_view_t view;
    cnor_status_t status = cnor_module_image_authenticate(bytes, size, verifier, &view);
    if (status != CNOR_OK)
    {
        return status;
    }
    return cnor_module_image_load_bound(image, runtime, view.bytes, view.size, backend, context,
                                        bindings);
}
