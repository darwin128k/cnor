/**
 * @file
 * @brief Replaceable trusted signature verifier contract.
 */
#ifndef CNOR_MODULE_IMAGE_SIGNED_VERIFIER_H
#define CNOR_MODULE_IMAGE_SIGNED_VERIFIER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Authenticate the complete signed message against an external trust policy.
 * The key identity selects a provisioned trusted public key. An image never
 * supplies its own trusted key. Unknown algorithms and keys must fail closed.
 * All byte arrays are read-only and borrowed only for this call.
 * @param[in,out] context Trusted verifier state and key policy.
 * @param[in] algorithm Nonzero signature algorithm identity.
 * @param[in] key Nonzero trusted key identity.
 * @param[in] message Complete envelope header followed by inner image bytes.
 * @param[in] message_size Exact message length in bytes.
 * @param[in] signature Detached signature bytes.
 * @param[in] signature_size Exact signature length in bytes.
 * @return true only when the signature and trust policy both succeed.
 */
typedef bool (*cnor_module_verify_fn_t)(void *context, uint32_t algorithm, uint32_t key,
                                        const uint8_t *message, size_t message_size,
                                        const uint8_t *signature, size_t signature_size);

/**
 * @brief Caller-selected trusted verification backend.
 */
struct cnor_module_verifier
{
    /**
     * @brief Required signature and trust policy callback.
     */
    cnor_module_verify_fn_t verify;
    /**
     * @brief Borrowed trusted state.
     */
    void *context;
};
/**
 * @brief Alias for one verifier descriptor.
 */
typedef struct cnor_module_verifier cnor_module_verifier_t;
#endif
