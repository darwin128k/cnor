/**
 * @file
 * @brief Real RFC 8032 interoperability and trusted key policy tests.
 */
#include "adapters/crypto/ed25519/ed25519.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Fail the current test if a condition is false.
 * @param[in] condition Test assertion.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Verify the published RFC 8032 section 7.1 Test 2 signature.
 * @return Zero for successful assertions.
 */
int
main(void)
{
    cnor_ed25519_key_t key = {7, {0x3d, 0x40, 0x17, 0xc3, 0xe8, 0x43, 0x89, 0x5a, 0x92, 0xb7, 0x0a,
                                  0xa7, 0x4d, 0x1b, 0x7e, 0xbc, 0x9c, 0x98, 0x2c, 0xcf, 0x2e, 0xc4,
                                  0x96, 0x8c, 0xc0, 0xcd, 0x55, 0xf1, 0x2a, 0xf4, 0x66, 0x0c}};
    uint8_t signature[CNOR_MODULE_ED25519_SIGNATURE_BYTES] = {
        0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8, 0x72, 0x0e, 0x82, 0x0b, 0x5f,
        0x64, 0x25, 0x40, 0xa2, 0xb2, 0x7b, 0x54, 0x16, 0x50, 0x3f, 0x8f, 0xb3, 0x76,
        0x22, 0x23, 0xeb, 0xdb, 0x69, 0xda, 0x08, 0x5a, 0xc1, 0xe4, 0x3e, 0x15, 0x99,
        0x6e, 0x45, 0x8f, 0x36, 0x13, 0xd0, 0xf1, 0x1d, 0x8c, 0x38, 0x7b, 0x2e, 0xae,
        0xb4, 0x30, 0x2a, 0xee, 0xb0, 0x0d, 0x29, 0x16, 0x12, 0xbb, 0x0c, 0x00};
    uint8_t message = 0x72;
    cnor_ed25519_trust_t trust;
    cnor_module_verifier_t verifier;
    cnor_ed25519_key_t duplicate[] = {key, key};
    CHECK(!cnor_ed25519_init(&verifier, &trust, duplicate, 2));
    cnor_ed25519_key_t zero = {8, {0}};
    CHECK(!cnor_ed25519_init(&verifier, &trust, &zero, 1));
    CHECK(cnor_ed25519_init(&verifier, &trust, &key, 1));
    CHECK(verifier.verify(verifier.context, CNOR_MODULE_SIGNED_ED25519, 7, &message, 1, signature,
                          sizeof(signature)));
    CHECK(!verifier.verify(verifier.context, CNOR_MODULE_SIGNED_ED25519, 8, &message, 1, signature,
                           sizeof(signature)));
    CHECK(!verifier.verify(verifier.context, 99, 7, &message, 1, signature, sizeof(signature)));
    CHECK(!verifier.verify(verifier.context, CNOR_MODULE_SIGNED_ED25519, 7, &message, 1, signature,
                           sizeof(signature) - 1u));
    message ^= 1u;
    CHECK(!verifier.verify(verifier.context, CNOR_MODULE_SIGNED_ED25519, 7, &message, 1, signature,
                           sizeof(signature)));
    message ^= 1u;
    signature[0] ^= 1u;
    CHECK(!verifier.verify(verifier.context, CNOR_MODULE_SIGNED_ED25519, 7, &message, 1, signature,
                           sizeof(signature)));
    signature[0] ^= 1u;
    cnor_ed25519_key_t other = key;
    other.bytes[0] ^= 1u;
    CHECK(cnor_ed25519_init(&verifier, &trust, &other, 1));
    CHECK(!verifier.verify(verifier.context, CNOR_MODULE_SIGNED_ED25519, 7, &message, 1, signature,
                           sizeof(signature)));
    return 0;
}
