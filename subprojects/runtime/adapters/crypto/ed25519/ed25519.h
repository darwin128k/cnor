/**
 * @file
 * @brief Optional standard Ed25519 verification using externally supplied Monocypher.
 */
#ifndef CNOR_CRYPTO_ED25519_H
#define CNOR_CRYPTO_ED25519_H

#include "cnor/module/image/signed/format.h"
#include "cnor/module/image/signed/verifier.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Maximum externally provisioned trusted keys per adapter.
 */
#ifndef CNOR_ED25519_MAX_KEYS
#    define CNOR_ED25519_MAX_KEYS 32u

#endif /* CNOR_ED25519_MAX_KEYS */

/**
 * @brief One trusted public key bound to a local nonzero identity.
 * Keys must be generated and provisioned through a trusted process;
 * no image-supplied key is accepted.
 */
struct cnor_ed25519_key
{
    /**
     * @brief Local trusted key identity.
     */
    cnor_uint32_t id;
    /**
     * @brief Standard encoded Ed25519 public key bytes.
     */
    cnor_uint8_t bytes[CNOR_MODULE_ED25519_KEY_BYTES];
};
/**
 * @brief Alias for one trusted public key record.
 */
typedef struct cnor_ed25519_key cnor_ed25519_key_t;

/**
 * @brief Stable caller-owned trust store, independent of source media.
 */
struct cnor_ed25519_trust
{
    /**
     * @brief Borrowed immutable provisioned key array.
     */
    const cnor_ed25519_key_t *keys;
    /**
     * @brief Number of trusted keys.
     */
    cnor_size_t count;
};
/**
 * @brief Alias for one immutable key policy.
 */
typedef struct cnor_ed25519_trust cnor_ed25519_trust_t;

/**
 * @brief Initialize a verifier for standard Ed25519 signatures and exact trusted IDs.
 * The key array and trust descriptor remain immutable while used.
 * @param[out] verifier Writable verifier descriptor.
 * @param[out] trust Caller-owned stable policy state.
 * @param[in] keys Provisioned immutable public keys.
 * @param[in] count Nonzero bounded key count.
 * @return true for nonzero distinct trusted key identities.
 */
cnor_bool_t
cnor_ed25519_init(cnor_module_verifier_t *verifier, cnor_ed25519_trust_t *trust,
                  const cnor_ed25519_key_t *keys, cnor_size_t count);

#endif /* CNOR_CRYPTO_ED25519_H */
