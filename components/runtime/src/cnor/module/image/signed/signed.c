/**
 * @file
 * @brief Validate signed envelope lengths and authenticate before native staging.
 */
#include "cnor/module/image/signed.h"
#include "cnor/module/image/signed/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

cnor_status_t
cnor_module_image_authenticate(const lh_u8_t *bytes, lh_usize_t size,
                               const cnor_module_verifier_t *verifier,
                               cnor_module_signed_view_t *view)
{
    if (!verifier || !verifier->verify || !view)
    {
        return CNOR_INVALID;
    }
    if (!bytes || size < CNOR_MODULE_SIGNED_HEADER_BYTES ||
        lh_bit_unpack_le32(bytes) != CNOR_MODULE_SIGNED_MAGIC ||
        lh_bit_unpack_le32(bytes + CNOR_MODULE_SIGNED_VERSION_OFFSET) != CNOR_MODULE_SIGNED_VERSION)
    {
        return CNOR_AUTH_FAILED;
    }
    lh_u32_t algorithm = lh_bit_unpack_le32(bytes + CNOR_MODULE_SIGNED_ALGORITHM_OFFSET);
    lh_u32_t key = lh_bit_unpack_le32(bytes + CNOR_MODULE_SIGNED_KEY_OFFSET);
    lh_u32_t length = lh_bit_unpack_le32(bytes + CNOR_MODULE_SIGNED_IMAGE_OFFSET);
    lh_u32_t signature_size = lh_bit_unpack_le32(bytes + CNOR_MODULE_SIGNED_SIGNATURE_OFFSET);
    lh_usize_t available = size - CNOR_MODULE_SIGNED_HEADER_BYTES;
    if (!algorithm || !key || !length || !signature_size ||
        signature_size > CNOR_MODULE_SIGNED_MAX_SIGNATURE || length > available ||
        signature_size != available - length)
    {
        return CNOR_AUTH_FAILED;
    }
    lh_usize_t message_size = CNOR_MODULE_SIGNED_HEADER_BYTES + (lh_usize_t)length;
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
                              const lh_u8_t *bytes, lh_usize_t size,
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
