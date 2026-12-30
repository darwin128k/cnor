/**
 * @file
 * @brief Adapt Monocypher's RFC 8032 verifier without exposing cryptography to the loader.
 */
#include "adapters/crypto/ed25519/ed25519.h"
#include "monocypher-ed25519.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Reject obviously invalid unprovisioned public key encodings.
 * @param[in] bytes Fixed-size trusted public key.
 * @return true if nonzero and not the encoded identity.
 */
static cnor_bool_t
nontrivial(const cnor_uint8_t *bytes)
{
    cnor_uint8_t rest = 0;
    for (cnor_size_t i = 1; i < CNOR_MODULE_ED25519_KEY_BYTES; ++i)
    {
        rest |= bytes[i];
    }
    return rest || bytes[0] > 1u;
}

/**
 * @brief Verify a detached signature against one exact provisioned public key.
 * @param[in,out] context Immutable validated trust store.
 * @param[in] algorithm Required standard Ed25519 identity.
 * @param[in] key Requested trusted key identity.
 * @param[in] message Readable complete signed message.
 * @param[in] message_size Message byte length.
 * @param[in] signature Readable detached signature.
 * @param[in] signature_size Exact signature byte length.
 * @return true only after successful cryptographic verification.
 */
static cnor_bool_t
verify(void *context, cnor_uint32_t algorithm, cnor_uint32_t key, const cnor_uint8_t *message,
       cnor_size_t message_size, const cnor_uint8_t *signature, cnor_size_t signature_size)
{
    const cnor_ed25519_trust_t *trust = context;
    if (!trust || algorithm != CNOR_MODULE_SIGNED_ED25519 || !key || !message || !signature ||
        signature_size != CNOR_MODULE_ED25519_SIGNATURE_BYTES)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < trust->count; ++i)
    {
        if (trust->keys[i].id == key)
        {
            return crypto_ed25519_check(signature, trust->keys[i].bytes, message, message_size) ==
                   0;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_ed25519_init(cnor_module_verifier_t *verifier, cnor_ed25519_trust_t *trust,
                  const cnor_ed25519_key_t *keys, cnor_size_t count)
{
    if (!verifier || !trust || !keys || !count || count > CNOR_ED25519_MAX_KEYS)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        if (!keys[i].id || !nontrivial(keys[i].bytes))
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            if (keys[j].id == keys[i].id)
            {
                return CNOR_FALSE;
            }
        }
    }
    trust->keys = keys;
    trust->count = count;
    verifier->verify = verify;
    verifier->context = trust;
    return CNOR_TRUE;
}
