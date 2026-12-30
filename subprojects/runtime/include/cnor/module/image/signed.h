/**
 * @file
 * @brief Optional fail-closed authenticated entry to the native module loader.
 */
#ifndef CNOR_MODULE_IMAGE_SIGNED_H
#define CNOR_MODULE_IMAGE_SIGNED_H

#include "cnor/module/image.h"
#include "cnor/module/image/signed/verifier.h"
#include "cnor/module/image/signed/view.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Authenticate an envelope without staging or invoking module code.
 * @param[in] bytes Exclusive immutable complete envelope.
 * @param[in] size Exact envelope length in bytes.
 * @param[in] verifier Trusted signature verifier and key policy.
 * @param[out] view Borrowed authenticated result, unchanged on failure.
 * @return CNOR_OK on valid authentication; otherwise an explicit error.
 */
cnor_status_t
cnor_module_image_authenticate(const cnor_uint8_t *bytes, cnor_size_t size,
                               const cnor_module_verifier_t *verifier,
                               cnor_module_signed_view_t *view);

/**
 * @brief Check envelope authenticity before staging any executable bytes.
 * The caller owns an exclusive stable input buffer for the full call.
 * The signed message includes every envelope header and inner module byte.
 * There is no fallback to unsigned loading.
 * @param[in,out] image Stable detached module image state.
 * @param[in,out] runtime Initialized serialized runtime namespace.
 * @param[in] bytes Complete immutable signed envelope, borrowed for this call.
 * @param[in] size Exact envelope length in bytes.
 * @param[in] backend Trusted exclusive code backend.
 * @param[in,out] context Trusted module callback context.
 * @param[in,out] bindings Trusted native binding plan, null for unbound images.
 * @param[in] verifier Required trusted signature verifier and key policy.
 * @return CNOR_AUTH_FAILED for invalid envelope or failed authentication,
 * otherwise the ordinary native loader result.
 */
cnor_status_t
cnor_module_image_load_signed(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                              const cnor_uint8_t *bytes, cnor_size_t size,
                              const cnor_module_image_backend_t *backend, void *context,
                              const cnor_module_bindings_t *bindings,
                              const cnor_module_verifier_t *verifier);

#endif /* CNOR_MODULE_IMAGE_SIGNED_H */
