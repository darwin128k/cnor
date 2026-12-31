/**
 * @file
 * @brief Verify the numeric fixed contract against the hosted compiler ABI.
 */
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include <stdint.h>
#include <stdio.h>

/**
 * @brief The pair of declarations must denote the same C function type.
 * @param[in] i8 Signed 8-bit integer.
 * @param[in] u8 Unsigned 8-bit integer.
 * @param[in] i16 Signed 16-bit integer.
 * @param[in] u16 Unsigned 16-bit integer.
 * @param[in] i32 Signed 32-bit integer.
 * @param[in] u32 Unsigned 32-bit integer.
 * @param[in] i64 Signed 64-bit integer.
 * @param[in] u64 Unsigned 64-bit integer.
 */
void
lh_numeric_fixed_native_identity(int8_t *i8, uint8_t *u8, int16_t *i16, uint16_t *u16, int32_t *i32,
                                 uint32_t *u32, int64_t *i64, uint64_t *u64);

/**
 * @brief Redeclare the reference prototype with LH types to detect ABI incompatibility.
 * @param[in] i8 Signed 8-bit integer.
 * @param[in] u8 Unsigned 8-bit integer.
 * @param[in] i16 Signed 16-bit integer.
 * @param[in] u16 Unsigned 16-bit integer.
 * @param[in] i32 Signed 32-bit integer.
 * @param[in] u32 Unsigned 32-bit integer.
 * @param[in] i64 Signed 64-bit integer.
 * @param[in] u64 Unsigned 64-bit integer.
 */
void
lh_numeric_fixed_native_identity(lh_int8_t *i8, lh_uint8_t *u8, lh_int16_t *i16, lh_uint16_t *u16,
                                 lh_int32_t *i32, lh_uint32_t *u32, lh_int64_t *i64,
                                 lh_uint64_t *u64);

/**
 * @brief Report a failed test assertion.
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
 * @brief Verify values, limits and representation.
 * @return Zero for success.
 */
int
main(void)
{
    CHECK(LH_CHAR_BITS == 8);
    CHECK(LH_INT8_MIN == INT8_MIN && LH_INT8_MAX == INT8_MAX && LH_UINT8_MAX == UINT8_MAX);
    CHECK(LH_INT16_MIN == INT16_MIN && LH_INT16_MAX == INT16_MAX && LH_UINT16_MAX == UINT16_MAX);
    CHECK(LH_INT32_MIN == INT32_MIN && LH_INT32_MAX == INT32_MAX && LH_UINT32_MAX == UINT32_MAX);
    CHECK(LH_INT64_MIN == INT64_MIN && LH_INT64_MAX == INT64_MAX && LH_UINT64_MAX == UINT64_MAX);
    CHECK(LH_UINT64_C(0x100000000) == UINT64_C(0x100000000));
    lh_uint64_t value = LH_UINT64_MAX;
    CHECK(value + 1u == 0);
    CHECK((lh_uint8_t)(LH_UINT8_MAX + 1u) == 0);
    return 0;
}
