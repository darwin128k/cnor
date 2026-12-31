/**
 * @file
 * @brief Focused tests for the independent text/utf16 contract.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/text/utf16.h"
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
        uint32_t scalars[] = {0, 0x7f, 0xd7ff, 0xe000, 0xffff, 0x10000, 0x1f600, 0x10ffff};
        uint16_t vectors[][2] = {{0},      {0x7f},           {0xd7ff},         {0xe000},
                                 {0xffff}, {0xd800, 0xdc00}, {0xd83d, 0xde00}, {0xdbff, 0xdfff}};
        for (size_t i = 0; i < sizeof(scalars) / sizeof(*scalars); ++i)
        {
            size_t n = scalars[i] < 0x10000 ? 1 : 2;
            uint16_t output[3] = {0, 0, 0x5a5a};
            uint32_t scalar = UINT32_MAX;
            CHECK(cnor_text_utf16_decode(vectors[i], n, &scalar) == n && scalar == scalars[i]);
            CHECK(cnor_text_utf16_encode(scalar, output, n) == n);
            CHECK(!memcmp(output, vectors[i], n * sizeof(*output)) && output[2] == 0x5a5a);
        }
    }
    else if (!strcmp(argv[1], "malformed"))
    {
        uint16_t invalid[][2] = {
            {0xdc00, 0xd800}, {0xd800, 0x20}, {0xdbff, 0xd800}, {0xdfff, 0xdfff}};
        uint32_t scalar = 42;
        for (size_t i = 0; i < sizeof(invalid) / sizeof(*invalid); ++i)
        {
            CHECK(!cnor_text_utf16_decode(invalid[i], 2, &scalar) && scalar == 42);
        }
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        uint16_t pair[] = {0xd83d, 0xde00};
        uint16_t output[] = {7, 7};
        uint32_t scalar = 42;
        CHECK(!cnor_text_utf16_decode(pair, 1, &scalar) && scalar == 42);
        CHECK(!cnor_text_utf16_decode(pair, 0, &scalar) && scalar == 42);
        CHECK(!cnor_text_utf16_decode(NULL, 2, &scalar));
        CHECK(!cnor_text_utf16_decode(pair, 2, NULL));
        CHECK(!cnor_text_utf16_encode(0x1f600, output, 1));
        CHECK(!cnor_text_utf16_encode(0x110000, output, 2));
        CHECK(!cnor_text_utf16_encode(0xdfff, output, 2));
        CHECK(!cnor_text_utf16_encode(0, output, 0));
        CHECK(!cnor_text_utf16_encode(0, NULL, 2));
        CHECK(output[0] == 7 && output[1] == 7);
    }
    else if (!strcmp(argv[1], "roundtrip"))
    {
        for (uint32_t scalar = 0; scalar <= 0x10ffffu; ++scalar)
        {
            uint16_t output[2];
            uint32_t decoded = UINT32_MAX;
            size_t n = cnor_text_utf16_encode(scalar, output, 2);
            if (scalar >= 0xd800u && scalar <= 0xdfffu)
            {
                CHECK(!n);
            }
            else
            {
                CHECK(n && cnor_text_utf16_decode(output, n, &decoded) == n && decoded == scalar);
            }
        }
    }
    else if (!strcmp(argv[1], "transcode"))
    {
        uint16_t text[] = {'A', 0x00e9, 0x0422, 0xd83d, 0xde00};
        uint16_t broken[] = {0xd83d, 'x'};
        uint16_t pair[] = {0xd83d, 0xde00};
        uint8_t output[16];
        memset(output, 0x5a, sizeof(output));
        CHECK(cnor_text_utf16_to_utf8(text, 5, output, sizeof(output)) == 9);
        CHECK(!memcmp(output, "A\xc3\xa9\xd0\xa2\xf0\x9f\x98\x80", 9));
        memset(output, 0x5a, sizeof(output));
        CHECK(!cnor_text_utf16_to_utf8(broken, 2, output, sizeof(output)) && output[0] == 0x5a);
        memset(output, 0x5a, sizeof(output));
        CHECK(!cnor_text_utf16_to_utf8(pair, 2, output, 3) && output[0] == 0x5a);
        CHECK(!cnor_text_utf16_to_utf8(NULL, 1, output, sizeof(output)));
        CHECK(!cnor_text_utf16_to_utf8(text, 5, NULL, sizeof(output)));
        CHECK(!cnor_text_utf16_to_utf8(text, 5, output, 0));
        CHECK(!cnor_text_utf16_to_utf8(text, 0, output, sizeof(output)));
    }
    else
    {
        return 1;
    }
    return 0;
}
