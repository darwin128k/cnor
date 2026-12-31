/**
 * @file
 * @brief Independent known-byte vectors and unaligned binary encoding tests.
 */
#include <stdint.h>
#include "lh/bit/endian.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Fail the current test at a false assertion.
 */
#ifndef CHECK
#    define CHECK(x)                                                                               \
        do                                                                                         \
        {                                                                                          \
            if (!(x))                                                                              \
            {                                                                                      \
                fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Run selected independent read/write test.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for a failed assertion or unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    const uint8_t le[] = {0xaa, 0x08, 0x97, 0x56, 0x45, 0x34, 0x23, 0x12, 0xf1, 0xaa};
    const uint8_t be[] = {0xaa, 0xf1, 0x12, 0x23, 0x34, 0x45, 0x56, 0x97, 0x08, 0xaa};
    uint8_t out[sizeof(le)];
    memset(out, 0xaa, sizeof(out));
    if (!strcmp(argv[1], "read_le"))
    {
        CHECK(lh_bit_endian_read_le16(le + 1) == UINT16_C(0x9708));
        CHECK(lh_bit_endian_read_le32(le + 1) == UINT32_C(0x45569708));
        CHECK(lh_bit_endian_read_le64(le + 1) == UINT64_C(0xf112233445569708));
    }
    else if (!strcmp(argv[1], "read_be"))
    {
        CHECK(lh_bit_endian_read_be16(be + 1) == UINT16_C(0xf112));
        CHECK(lh_bit_endian_read_be32(be + 1) == UINT32_C(0xf1122334));
        CHECK(lh_bit_endian_read_be64(be + 1) == UINT64_C(0xf112233445569708));
    }
    else if (!strcmp(argv[1], "write_le"))
    {
        lh_bit_endian_write_le16(out + 1, UINT16_C(0x9708));
        CHECK(!memcmp(out + 1, le + 1, 2) && out[3] == 0xaa && out[0] == 0xaa);
        lh_bit_endian_write_le32(out + 1, UINT32_C(0x45569708));
        CHECK(!memcmp(out + 1, le + 1, 4) && out[5] == 0xaa && out[0] == 0xaa);
        lh_bit_endian_write_le64(out + 1, UINT64_C(0xf112233445569708));
        CHECK(!memcmp(out, le, sizeof(out)));
    }
    else if (!strcmp(argv[1], "write_be"))
    {
        lh_bit_endian_write_be16(out + 1, UINT16_C(0xf112));
        CHECK(!memcmp(out + 1, be + 1, 2) && out[3] == 0xaa && out[0] == 0xaa);
        lh_bit_endian_write_be32(out + 1, UINT32_C(0xf1122334));
        CHECK(!memcmp(out + 1, be + 1, 4) && out[5] == 0xaa && out[0] == 0xaa);
        lh_bit_endian_write_be64(out + 1, UINT64_C(0xf112233445569708));
        CHECK(!memcmp(out, be, sizeof(out)));
    }
    else if (!strcmp(argv[1], "limits"))
    {
        lh_bit_endian_write_le64(out + 1, UINT64_MAX);
        CHECK(lh_bit_endian_read_be64(out + 1) == UINT64_MAX);
        CHECK(lh_bit_endian_read_le32(out + 1) == UINT32_MAX);
        CHECK(lh_bit_endian_read_be16(out + 1) == UINT16_MAX);
        lh_bit_endian_write_be64(out + 1, 0);
        CHECK(!lh_bit_endian_read_le64(out + 1));
        CHECK(!lh_bit_endian_read_be32(out + 1));
        CHECK(!lh_bit_endian_read_le16(out + 1));
        CHECK(out[0] == 0xaa && out[9] == 0xaa);
    }
    else
    {
        return 1;
    }
    return 0;
}
