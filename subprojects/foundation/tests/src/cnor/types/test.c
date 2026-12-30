/**
 * @file
 * @brief Verify independent CNOR primitives against the hosted compiler ABI.
 */
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"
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
cnor_types_native_identity(int8_t *i8, uint8_t *u8, int16_t *i16, uint16_t *u16, int32_t *i32,
                           uint32_t *u32, int64_t *i64, uint64_t *u64, size_t *size,
                           ptrdiff_t *difference, uintptr_t *address, intptr_t *signed_address,
                           bool *logical);

/**
 * @brief Redeclare the reference prototype with CNOR types to detect ABI incompatibility.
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
cnor_types_native_identity(cnor_int8_t *i8, cnor_uint8_t *u8, cnor_int16_t *i16, cnor_uint16_t *u16,
                           cnor_int32_t *i32, cnor_uint32_t *u32, cnor_int64_t *i64,
                           cnor_uint64_t *u64, cnor_size_t *size, cnor_ptrdiff_t *difference,
                           cnor_uintptr_t *address, cnor_intptr_t *signed_address,
                           cnor_bool_t *logical);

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
        CHECK(CNOR_CHAR_BITS == 8);
        CHECK(CNOR_INT8_MIN == INT8_MIN && CNOR_INT8_MAX == INT8_MAX &&
              CNOR_UINT8_MAX == UINT8_MAX);
        CHECK(CNOR_INT16_MIN == INT16_MIN && CNOR_INT16_MAX == INT16_MAX &&
              CNOR_UINT16_MAX == UINT16_MAX);
        CHECK(CNOR_INT32_MIN == INT32_MIN && CNOR_INT32_MAX == INT32_MAX &&
              CNOR_UINT32_MAX == UINT32_MAX);
        CHECK(CNOR_INT64_MIN == INT64_MIN && CNOR_INT64_MAX == INT64_MAX &&
              CNOR_UINT64_MAX == UINT64_MAX);
        CHECK(CNOR_UINT64_C(0x100000000) == UINT64_C(0x100000000));
        cnor_uint64_t value = CNOR_UINT64_MAX;
        CHECK(value + 1u == 0);
        CHECK((cnor_uint8_t)(CNOR_UINT8_MAX + 1u) == 0);
    }
    else if (!strcmp(argv[1], "size"))
    {
        CHECK(CNOR_SIZE_MAX == SIZE_MAX && CNOR_PTRDIFF_MAX == PTRDIFF_MAX &&
              CNOR_PTRDIFF_MIN == PTRDIFF_MIN);
        cnor_uint8_t bytes[8];
        cnor_size_t size = sizeof(bytes);
        cnor_ptrdiff_t difference = &bytes[0] - &bytes[7];
        CHECK(size == 8 && difference == -7);
    }
    else if (!strcmp(argv[1], "address"))
    {
        CHECK(CNOR_UINTPTR_MAX == UINTPTR_MAX && CNOR_INTPTR_MAX == INTPTR_MAX &&
              CNOR_INTPTR_MIN == INTPTR_MIN);
        cnor_uint8_t object = 0x5a;
        cnor_uintptr_t address = (cnor_uintptr_t)&object;
        cnor_intptr_t signed_address = (cnor_intptr_t)&object;
        CHECK(*(cnor_uint8_t *)address == 0x5a && (void *)signed_address == &object);
    }
    else if (!strcmp(argv[1], "boolean"))
    {
        cnor_bool_t logical = 27;
        CHECK(logical == CNOR_TRUE && logical == true);
        logical = -3;
        CHECK(logical == CNOR_TRUE);
        logical = 0;
        CHECK(logical == CNOR_FALSE && logical == false);
    }
    else if (!strcmp(argv[1], "null"))
    {
        cnor_uint8_t *pointer = CNOR_NULL;
        int (*function)(void) = CNOR_NULL;
        CHECK(pointer == NULL && function == NULL);
    }
    else
    {
        return 1;
    }
    return 0;
}
