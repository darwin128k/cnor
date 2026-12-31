/**
 * @file
 * @brief Focused tests for the independent text/utf8 contract.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/text/utf8.h"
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
 * @brief Run the selected focused contract test.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for failure.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (!strcmp(argv[1], "vectors"))
    {
        uint32_t scalars[] = {0,      0x7f,   0x80,    0x7ff,   0x800,   0xd7ff,
                              0xe000, 0xffff, 0x10000, 0x1f600, 0x10ffff};
        uint8_t vectors[][4] = {{0},
                                {0x7f},
                                {0xc2, 0x80},
                                {0xdf, 0xbf},
                                {0xe0, 0xa0, 0x80},
                                {0xed, 0x9f, 0xbf},
                                {0xee, 0x80, 0x80},
                                {0xef, 0xbf, 0xbf},
                                {0xf0, 0x90, 0x80, 0x80},
                                {0xf0, 0x9f, 0x98, 0x80},
                                {0xf4, 0x8f, 0xbf, 0xbf}};
        size_t lengths[] = {1, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4};
        for (size_t i = 0; i < sizeof(scalars) / sizeof(*scalars); ++i)
        {
            uint8_t output[5] = {0, 0, 0, 0, 0x5a};
            uint32_t scalar = UINT32_MAX;
            CHECK(cnor_text_utf8_decode(vectors[i], lengths[i], &scalar) == lengths[i]);
            CHECK(scalar == scalars[i]);
            CHECK(cnor_text_utf8_encode(scalar, output, lengths[i]) == lengths[i]);
            CHECK(!memcmp(output, vectors[i], lengths[i]) && output[4] == 0x5a);
        }
    }
    else if (!strcmp(argv[1], "malformed"))
    {
        uint8_t invalid[][4] = {{0x80},
                                {0xc0, 0x80},
                                {0xc1, 0xbf},
                                {0xe0, 0x80, 0x80},
                                {0xf0, 0x80, 0x80, 0x80},
                                {0xed, 0xa0, 0x80},
                                {0xf4, 0x90, 0x80, 0x80},
                                {0xf5, 0x80, 0x80, 0x80},
                                {0xff},
                                {0xe2, 0x28, 0xa1}};
        uint32_t scalar = 42;
        for (size_t i = 0; i < sizeof(invalid) / sizeof(*invalid); ++i)
        {
            CHECK(!cnor_text_utf8_decode(invalid[i], sizeof(invalid[i]), &scalar) && scalar == 42);
        }
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        uint8_t bytes[] = {0xf0, 0x9f, 0x98, 0x80};
        uint32_t scalar = 42;
        uint8_t output[] = {7, 7, 7, 7};
        for (size_t n = 0; n < sizeof(bytes); ++n)
        {
            CHECK(!cnor_text_utf8_decode(bytes, n, &scalar) && scalar == 42);
            CHECK(!cnor_text_utf8_encode(0x1f600, output, n));
            CHECK(output[0] == 7 && output[1] == 7 && output[2] == 7 && output[3] == 7);
        }
        CHECK(!cnor_text_utf8_decode(NULL, 4, &scalar));
        CHECK(!cnor_text_utf8_decode(bytes, 4, NULL));
        CHECK(!cnor_text_utf8_encode(0x110000, output, 4));
        CHECK(!cnor_text_utf8_encode(0xd800, output, 4));
        CHECK(!cnor_text_utf8_encode(0, NULL, 4));
        CHECK(output[0] == 7 && output[3] == 7);
    }
    else if (!strcmp(argv[1], "roundtrip"))
    {
        for (uint32_t scalar = 0; scalar <= 0x10ffffu; ++scalar)
        {
            uint8_t output[4];
            uint32_t decoded = UINT32_MAX;
            size_t n = cnor_text_utf8_encode(scalar, output, sizeof(output));
            if (scalar >= 0xd800u && scalar <= 0xdfffu)
            {
                CHECK(!n);
            }
            else
            {
                CHECK(n && cnor_text_utf8_decode(output, n, &decoded) == n && decoded == scalar);
            }
        }
    }
    else
    {
        return 1;
    }
    return 0;
}
