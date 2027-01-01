/**
 * @file
 * @brief Focused tests for the independent UTF-16 contract.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/fs/utf16.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Run the selected focused contract test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    if (!strcmp(selected, "vectors"))
    {
        lh_u32_t scalars[] = {0, 0x7f, 0xd7ff, 0xe000, 0xffff, 0x10000, 0x1f600, 0x10ffff};
        lh_u16_t vectors[][2] = {{0},      {0x7f},           {0xd7ff},         {0xe000},
                                 {0xffff}, {0xd800, 0xdc00}, {0xd83d, 0xde00}, {0xdbff, 0xdfff}};
        for (lh_usize_t i = 0; i < sizeof(scalars) / sizeof(*scalars); ++i)
        {
            lh_usize_t n = scalars[i] < 0x10000 ? 1 : 2;
            lh_u16_t output[3] = {0, 0, 0x5a5a};
            lh_u32_t scalar = UINT32_MAX;
            lh_test_require(test, cnor_fs_utf16_decode(vectors[i], n, &scalar) == n &&
                                      scalar == scalars[i]);
            lh_test_require(test, cnor_fs_utf16_encode(scalar, output, n) == n);
            lh_test_require(test, !memcmp(output, vectors[i], n * sizeof(*output)) &&
                                      output[2] == 0x5a5a);
        }
    }
    else if (!strcmp(selected, "malformed"))
    {
        lh_u16_t invalid[][2] = {
            {0xdc00, 0xd800}, {0xd800, 0x20}, {0xdbff, 0xd800}, {0xdfff, 0xdfff}};
        lh_u32_t scalar = 42;
        for (lh_usize_t i = 0; i < sizeof(invalid) / sizeof(*invalid); ++i)
        {
            lh_test_require(test, !cnor_fs_utf16_decode(invalid[i], 2, &scalar) && scalar == 42);
        }
    }
    else if (!strcmp(selected, "bounds"))
    {
        lh_u16_t pair[] = {0xd83d, 0xde00};
        lh_u16_t output[] = {7, 7};
        lh_u32_t scalar = 42;
        lh_test_require(test, !cnor_fs_utf16_decode(pair, 1, &scalar) && scalar == 42);
        lh_test_require(test, !cnor_fs_utf16_decode(pair, 0, &scalar) && scalar == 42);
        lh_test_require(test, !cnor_fs_utf16_decode(NULL, 2, &scalar));
        lh_test_require(test, !cnor_fs_utf16_decode(pair, 2, NULL));
        lh_test_require(test, !cnor_fs_utf16_encode(0x1f600, output, 1));
        lh_test_require(test, !cnor_fs_utf16_encode(0x110000, output, 2));
        lh_test_require(test, !cnor_fs_utf16_encode(0xdfff, output, 2));
        lh_test_require(test, !cnor_fs_utf16_encode(0, output, 0));
        lh_test_require(test, !cnor_fs_utf16_encode(0, NULL, 2));
        lh_test_require(test, output[0] == 7 && output[1] == 7);
    }
    else if (!strcmp(selected, "roundtrip"))
    {
        for (lh_u32_t scalar = 0; scalar <= 0x10ffffu; ++scalar)
        {
            lh_u16_t output[2];
            lh_u32_t decoded = UINT32_MAX;
            lh_usize_t n = cnor_fs_utf16_encode(scalar, output, 2);
            if (scalar >= 0xd800u && scalar <= 0xdfffu)
            {
                lh_test_require(test, !n);
            }
            else
            {
                lh_test_require(test, n && cnor_fs_utf16_decode(output, n, &decoded) == n &&
                                          decoded == scalar);
            }
        }
    }
    else if (!strcmp(selected, "transcode"))
    {
        lh_u16_t text[] = {'A', 0x00e9, 0x0422, 0xd83d, 0xde00};
        lh_u16_t broken[] = {0xd83d, 'x'};
        lh_u16_t pair[] = {0xd83d, 0xde00};
        lh_u8_t output[16];
        memset(output, 0x5a, sizeof(output));
        lh_test_require(test, cnor_fs_utf16_to_utf8(text, 5, output, sizeof(output)) == 9);
        lh_test_require(test, !memcmp(output, "A\xc3\xa9\xd0\xa2\xf0\x9f\x98\x80", 9));
        memset(output, 0x5a, sizeof(output));
        lh_test_require(test, !cnor_fs_utf16_to_utf8(broken, 2, output, sizeof(output)) &&
                                  output[0] == 0x5a);
        memset(output, 0x5a, sizeof(output));
        lh_test_require(test, !cnor_fs_utf16_to_utf8(pair, 2, output, 3) && output[0] == 0x5a);
        lh_test_require(test, !cnor_fs_utf16_to_utf8(NULL, 1, output, sizeof(output)));
        lh_test_require(test, !cnor_fs_utf16_to_utf8(text, 5, NULL, sizeof(output)));
        lh_test_require(test, !cnor_fs_utf16_to_utf8(text, 5, output, 0));
        lh_test_require(test, !cnor_fs_utf16_to_utf8(text, 0, output, sizeof(output)));
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.utf16", "vectors", run_case),
    lh_test_entry_initializer("fs.utf16", "malformed", run_case),
    lh_test_entry_initializer("fs.utf16", "bounds", run_case),
    lh_test_entry_initializer("fs.utf16", "roundtrip", run_case),
    lh_test_entry_initializer("fs.utf16", "transcode", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
