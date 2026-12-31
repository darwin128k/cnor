/**
 * @file
 * @brief Reflected CRC-32 checksum over ordinary byte ranges.
 *
 * The checksum is the standard ITU-T V.42 / IEEE 802.3 CRC-32 with the
 * reflected polynomial 0xedb88320. It verifies data integrity and is not a
 * cryptographic hash, a digital signature or a password digest.
 */
#ifndef LH_CHECKSUM_CRC32_H
#define LH_CHECKSUM_CRC32_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Reflected CRC-32 polynomial in its normal form.
 */
#ifndef LH_CHECKSUM_CRC32_POLYNOMIAL
#    define LH_CHECKSUM_CRC32_POLYNOMIAL 0xedb88320u

#endif /* LH_CHECKSUM_CRC32_POLYNOMIAL */

/**
 * @brief Initial CRC register value before any byte is processed.
 */
#ifndef LH_CHECKSUM_CRC32_INITIAL
#    define LH_CHECKSUM_CRC32_INITIAL 0xffffffffu

#endif /* LH_CHECKSUM_CRC32_INITIAL */

/**
 * @brief Value exclusive-ored into the CRC register after the last byte.
 */
#ifndef LH_CHECKSUM_CRC32_XOR_OUT
#    define LH_CHECKSUM_CRC32_XOR_OUT 0xffffffffu

#endif /* LH_CHECKSUM_CRC32_XOR_OUT */

/**
 * @brief Number of data bits processed per input byte.
 */
#ifndef LH_CHECKSUM_CRC32_BITS
#    define LH_CHECKSUM_CRC32_BITS 8u

#endif /* LH_CHECKSUM_CRC32_BITS */

/**
 * @brief Start a new checksum computation.
 * @return Initial CRC register value.
 *
 * The returned value is a running register, not a finished checksum.
 * Feed it to lh_checksum_crc32_update and finish it with
 * lh_checksum_crc32_final.
 */
lh_uint32_t
lh_checksum_crc32_init(void);

/**
 * @brief Continue a checksum computation over one byte range.
 * @param[in] crc Running CRC register value.
 * @param[in] data Readable bytes, or null only for a zero byte count.
 * @param[in] size Byte count to process.
 * @return Updated running CRC register value.
 *
 * The result is a running register, not a finished checksum.
 * A null range leaves the register unchanged.
 */
lh_uint32_t
lh_checksum_crc32_update(lh_uint32_t crc, const lh_uint8_t *data, lh_size_t size);

/**
 * @brief Finish a checksum computation.
 * @param[in] crc Running CRC register value.
 * @return Finished checksum value.
 */
lh_uint32_t
lh_checksum_crc32_final(lh_uint32_t crc);

/**
 * @brief Compute the checksum of one complete byte range.
 * @param[in] data Readable bytes, or null only for a zero byte count.
 * @param[in] size Byte count to process.
 * @return Finished checksum value.
 *
 * This is equivalent to finalizing update over the same range.
 * A null range is processed as an empty range.
 */
lh_uint32_t
lh_checksum_crc32(const lh_uint8_t *data, lh_size_t size);

#endif /* LH_CHECKSUM_CRC32_H */
