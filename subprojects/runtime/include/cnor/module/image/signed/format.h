/**
 * @file
 * @brief Pointer-free signed envelope around a complete native module image.
 */
#ifndef CNOR_MODULE_IMAGE_SIGNED_FORMAT_H
#define CNOR_MODULE_IMAGE_SIGNED_FORMAT_H

/**
 * @brief Little-endian envelope magic, bytes CNSG.
 */
#ifndef CNOR_MODULE_SIGNED_MAGIC
#    define CNOR_MODULE_SIGNED_MAGIC 0x47534e43u

#endif /* CNOR_MODULE_SIGNED_MAGIC */
/**
 * @brief Supported envelope format version.
 */
#ifndef CNOR_MODULE_SIGNED_VERSION
#    define CNOR_MODULE_SIGNED_VERSION 1u

#endif /* CNOR_MODULE_SIGNED_VERSION */
/**
 * @brief Signed header size in bytes.
 */
#ifndef CNOR_MODULE_SIGNED_HEADER_BYTES
#    define CNOR_MODULE_SIGNED_HEADER_BYTES 24u

#endif /* CNOR_MODULE_SIGNED_HEADER_BYTES */
/**
 * @brief Envelope version offset.
 */
#ifndef CNOR_MODULE_SIGNED_VERSION_OFFSET
#    define CNOR_MODULE_SIGNED_VERSION_OFFSET 4u

#endif /* CNOR_MODULE_SIGNED_VERSION_OFFSET */
/**
 * @brief Algorithm identity offset.
 */
#ifndef CNOR_MODULE_SIGNED_ALGORITHM_OFFSET
#    define CNOR_MODULE_SIGNED_ALGORITHM_OFFSET 8u

#endif /* CNOR_MODULE_SIGNED_ALGORITHM_OFFSET */
/**
 * @brief Trusted key identity offset.
 */
#ifndef CNOR_MODULE_SIGNED_KEY_OFFSET
#    define CNOR_MODULE_SIGNED_KEY_OFFSET 12u

#endif /* CNOR_MODULE_SIGNED_KEY_OFFSET */
/**
 * @brief Inner module image length offset.
 */
#ifndef CNOR_MODULE_SIGNED_IMAGE_OFFSET
#    define CNOR_MODULE_SIGNED_IMAGE_OFFSET 16u

#endif /* CNOR_MODULE_SIGNED_IMAGE_OFFSET */
/**
 * @brief Detached signature length offset.
 */
#ifndef CNOR_MODULE_SIGNED_SIGNATURE_OFFSET
#    define CNOR_MODULE_SIGNED_SIGNATURE_OFFSET 20u

#endif /* CNOR_MODULE_SIGNED_SIGNATURE_OFFSET */
/**
 * @brief Standard Ed25519 algorithm identity (RFC 8032, pure Ed25519).
 */
#ifndef CNOR_MODULE_SIGNED_ED25519
#    define CNOR_MODULE_SIGNED_ED25519 1u

#endif /* CNOR_MODULE_SIGNED_ED25519 */
/**
 * @brief Exact Ed25519 public key length.
 */
#ifndef CNOR_MODULE_ED25519_KEY_BYTES
#    define CNOR_MODULE_ED25519_KEY_BYTES 32u

#endif /* CNOR_MODULE_ED25519_KEY_BYTES */
/**
 * @brief Exact Ed25519 detached signature length.
 */
#ifndef CNOR_MODULE_ED25519_SIGNATURE_BYTES
#    define CNOR_MODULE_ED25519_SIGNATURE_BYTES 64u

#endif /* CNOR_MODULE_ED25519_SIGNATURE_BYTES */
/**
 * @brief Upper bound on an encoded detached signature.
 */
#ifndef CNOR_MODULE_SIGNED_MAX_SIGNATURE
#    define CNOR_MODULE_SIGNED_MAX_SIGNATURE 4096u

#endif /* CNOR_MODULE_SIGNED_MAX_SIGNATURE */
/**
 * @brief Encoded byte width in bits.
 */
#ifndef CNOR_MODULE_SIGNED_BYTE_SHIFT
#    define CNOR_MODULE_SIGNED_BYTE_SHIFT 8u

#endif /* CNOR_MODULE_SIGNED_BYTE_SHIFT */

#endif /* CNOR_MODULE_IMAGE_SIGNED_FORMAT_H */
