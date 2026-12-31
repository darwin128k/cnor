/**
 * @file
 * @brief Verify independent LH primitives against the hosted compiler ABI.
 */
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/address/types.h"
#include "lh/address/limits.h"
#include "lh/bool.h"
#include "lh/null.h"
#include "lh/address/width.h"
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/**
 * @brief The pair of declarations must denote the same C function type.
 * @param[in] i8 Signed octet.
 * @param[in] u8 Unsigned octet.
 * @param[in] i16 Signed 16-bit integer.
 * @param[in] u16 Unsigned 16-bit integer.
 * @param[in] i32 Signed 32-bit integer.
 * @param[in] u32 Unsigned 32-bit integer.
 * @param[in] i64 Signed 64-bit integer.
 * @param[in] u64 Unsigned 64-bit integer.
 * @param[in] size Native byte count.
 * @param[in] difference Pointer difference.
 * @param[in] address Unsigned object-pointer representation.
 * @param[in] signed_address Signed object-pointer representation.
 * @param[in] logical Logical value.
 */
void
lh_types_native_identity(int8_t *i8, uint8_t *u8, int16_t *i16, uint16_t *u16, int32_t *i32,
                         uint32_t *u32, int64_t *i64, uint64_t *u64, size_t *size,
                         ptrdiff_t *difference, uintptr_t *address, intptr_t *signed_address,
                         bool *logical);

/**
 * @brief Redeclare the reference prototype with LH types to detect ABI incompatibility.
 * @param[in] i8 Signed octet.
 * @param[in] u8 Unsigned octet.
 * @param[in] i16 Signed 16-bit integer.
 * @param[in] u16 Unsigned 16-bit integer.
 * @param[in] i32 Signed 32-bit integer.
 * @param[in] u32 Unsigned 32-bit integer.
 * @param[in] i64 Signed 64-bit integer.
 * @param[in] u64 Unsigned 64-bit integer.
 * @param[in] size Native byte count.
 * @param[in] difference Pointer difference.
 * @param[in] address Unsigned object-pointer representation.
 * @param[in] signed_address Signed object-pointer representation.
 * @param[in] logical Logical value.
 */
void
lh_types_native_identity(lh_int8_t *i8, lh_uint8_t *u8, lh_int16_t *i16, lh_uint16_t *u16,
                         lh_int32_t *i32, lh_uint32_t *u32, lh_int64_t *i64, lh_uint64_t *u64,
                         lh_size_t *size, lh_ptrdiff_t *difference, lh_uintptr_t *address,
                         lh_intptr_t *signed_address, lh_bool_t *logical);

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
 * @brief Verify the requested group of independent primitives.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (!strcmp(argv[1], "numeric"))
    {
        CHECK(LH_CHAR_BITS == 8);
        CHECK(LH_INT8_MIN == INT8_MIN && LH_INT8_MAX == INT8_MAX && LH_UINT8_MAX == UINT8_MAX);
        CHECK(LH_INT16_MIN == INT16_MIN && LH_INT16_MAX == INT16_MAX &&
              LH_UINT16_MAX == UINT16_MAX);
        CHECK(LH_INT32_MIN == INT32_MIN && LH_INT32_MAX == INT32_MAX &&
              LH_UINT32_MAX == UINT32_MAX);
        CHECK(LH_INT64_MIN == INT64_MIN && LH_INT64_MAX == INT64_MAX &&
              LH_UINT64_MAX == UINT64_MAX);
        CHECK(LH_UINT64_C(0x100000000) == UINT64_C(0x100000000));
        lh_uint64_t value = LH_UINT64_MAX;
        CHECK(value + 1u == 0);
        CHECK((lh_uint8_t)(LH_UINT8_MAX + 1u) == 0);
    }
    else if (!strcmp(argv[1], "size"))
    {
        CHECK(LH_SIZE_MAX == SIZE_MAX && LH_PTRDIFF_MAX == PTRDIFF_MAX &&
              LH_PTRDIFF_MIN == PTRDIFF_MIN);
        lh_uint8_t bytes[8];
        lh_size_t size = sizeof(bytes);
        lh_ptrdiff_t difference = &bytes[0] - &bytes[7];
        CHECK(size == 8 && difference == -7);
    }
    else if (!strcmp(argv[1], "address"))
    {
        CHECK(LH_UINTPTR_MAX == UINTPTR_MAX && LH_INTPTR_MAX == INTPTR_MAX &&
              LH_INTPTR_MIN == INTPTR_MIN);
        CHECK(LH_POINTER_ACTUAL_BITS == sizeof(void *) * CHAR_BIT);
        CHECK(LH_POINTER_BITS == LH_POINTER_BITS_AUTO || LH_POINTER_BITS == LH_POINTER_ACTUAL_BITS);
        lh_uint8_t object = 0x5a;
        lh_uintptr_t address = (lh_uintptr_t)&object;
        lh_intptr_t signed_address = (lh_intptr_t)&object;
        CHECK(*(lh_uint8_t *)address == 0x5a && (void *)signed_address == &object);
    }
    else if (!strcmp(argv[1], "boolean"))
    {
        lh_bool_t logical = 27;
        CHECK(logical == LH_TRUE && logical == true);
        logical = -3;
        CHECK(logical == LH_TRUE);
        logical = 0;
        CHECK(logical == LH_FALSE && logical == false);
    }
    else if (!strcmp(argv[1], "null"))
    {
        lh_uint8_t *pointer = LH_NULL;
        int (*function)(void) = LH_NULL;
        CHECK(pointer == NULL && function == NULL);
    }
    else
    {
        return 1;
    }
    return 0;
}
