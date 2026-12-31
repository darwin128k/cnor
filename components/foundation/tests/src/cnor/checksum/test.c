/**
 * @file
 * @brief Independent CRC-32 vectors and incremental checksum checks.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/checksum/crc32.h"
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
 * @brief Run selected CRC-32 check.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for failure.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (!strcmp(argv[1], "vector"))
    {
        /* The published CRC-32 check value for the ASCII digits 123456789. */
        const uint8_t digits[] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
        CHECK(cnor_checksum_crc32(digits, sizeof(digits)) == 0xcbf43926u);
    }
    else if (!strcmp(argv[1], "empty"))
    {
        CHECK(cnor_checksum_crc32(NULL, 0) == 0u);
        CHECK(cnor_checksum_crc32((const uint8_t *)"", 0) == 0u);
        CHECK(cnor_checksum_crc32_final(cnor_checksum_crc32_init()) == 0u);
    }
    else if (!strcmp(argv[1], "incremental"))
    {
        const uint8_t digits[] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
        uint32_t crc = cnor_checksum_crc32_init();
        for (size_t i = 0; i < sizeof(digits); ++i)
        {
            crc = cnor_checksum_crc32_update(crc, digits + i, 1);
        }
        CHECK(cnor_checksum_crc32_final(crc) == 0xcbf43926u);
        crc = cnor_checksum_crc32_init();
        crc = cnor_checksum_crc32_update(crc, digits, 4);
        crc = cnor_checksum_crc32_update(crc, digits + 4, 5);
        CHECK(cnor_checksum_crc32_final(crc) == 0xcbf43926u);
        crc = cnor_checksum_crc32_init();
        crc = cnor_checksum_crc32_update(crc, digits, 4);
        crc = cnor_checksum_crc32_update(crc, digits + 5, 4);
        CHECK(cnor_checksum_crc32_final(crc) != 0xcbf43926u);
    }
    else if (!strcmp(argv[1], "detects"))
    {
        uint8_t buffer[4] = {0x11, 0x22, 0x33, 0x44};
        uint32_t reference = cnor_checksum_crc32(buffer, sizeof(buffer));
        for (size_t i = 0; i < sizeof(buffer); ++i)
        {
            buffer[i] ^= 0x01u;
            CHECK(cnor_checksum_crc32(buffer, sizeof(buffer)) != reference);
            buffer[i] ^= 0x01u;
        }
        CHECK(cnor_checksum_crc32(buffer, sizeof(buffer)) == reference);
        /* A trailing zero byte is a different message of the same prefix. */
        uint8_t extended[5] = {0x11, 0x22, 0x33, 0x44, 0x00};
        CHECK(cnor_checksum_crc32(extended, sizeof(extended)) != reference);
    }
    else if (!strcmp(argv[1], "null"))
    {
        uint32_t crc = cnor_checksum_crc32_init();
        CHECK(cnor_checksum_crc32_update(crc, NULL, 4) == crc);
        CHECK(cnor_checksum_crc32(NULL, 4) == 0u);
    }
    else
    {
        return 1;
    }
    return 0;
}
