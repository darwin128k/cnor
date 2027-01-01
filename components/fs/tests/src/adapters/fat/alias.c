/**
 * @file
 * @brief Verify generated short names and the records of long ones.
 */
#include "cnor/fs/fat/alias.h"
#include "cnor/fs/fat/lfn.h"
#include "cnor/fs/fat/lfn/encode.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Report a failed assertion.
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
 * @brief Derive and number the alias of a name.
 * @param[in] text Name.
 * @param[in] number Number of the alias.
 * @param[in] expected Eleven padded bytes.
 * @return Zero for success.
 */
static int
alias_is(const char *text, lh_u32_t number, const char *expected)
{
    cnor_fs_fat_name_t name;
    lh_u8_t basis[11], alias[11];
    CHECK(cnor_fs_fat_name_parse(&text, &name));
    cnor_fs_fat_alias_derive(&name, basis);
    cnor_fs_fat_alias_number(basis, number, alias);
    CHECK(!memcmp(alias, expected, sizeof(alias)));
    CHECK(cnor_fs_fat_alias_recognize(basis, alias) == number);
    alias[10] ^= 1u;
    CHECK(!cnor_fs_fat_alias_recognize(basis, alias));
    return 0;
}

/**
 * @brief Compare aliases with the ones that other systems generate.
 * @return Zero for success.
 */
static int
test_alias(void)
{
    static const char *const foreign[] = {"MYNOT   TXT", "MYNOT~  TXT", "MYNOTE~0TXT",
                                          "MYNOT~01TXT", "MYNO~1  TXT", "MYNOTE~ATXT",
                                          "OTHERN~1TXT"};
    lh_u8_t basis[11];
    memcpy(basis, "MYNOTESOTXT", sizeof(basis));
    CHECK(!alias_is("my notes of today.txt", 1, "MYNOTE~1TXT"));
    CHECK(!alias_is("my notes of today.txt", 12, "MYNOT~12TXT"));
    CHECK(!alias_is("my notes of today.txt", 99999, "MY~99999TXT"));
    CHECK(!alias_is("a+b", 1, "A_B~1      "));
    CHECK(!alias_is("archive.tar.gz", 9, "ARCHIV~9GZ "));
    CHECK(!alias_is("page.html", 10, "PAGE~10 HTM"));
    CHECK(!alias_is(".config", 1, "CONFIG~1   "));
    CHECK(!alias_is(" .x", 1, "_~1     X  "));
    CHECK(!alias_is("\xd0\xb4\xd0\xb0.txt", 1, "__~1    TXT"));
    for (size_t i = 0; i < sizeof(foreign) / sizeof(foreign[0]); ++i)
    {
        CHECK(!cnor_fs_fat_alias_recognize(basis, (const lh_u8_t *)foreign[i]));
    }
    return 0;
}

/**
 * @brief Encode names of every length and read them back with the decoder.
 * @return Zero for success.
 */
static int
test_encode(void)
{
    char text[260];
    lh_u8_t entry[32] = "ALIAS~1 TXT", record[32];
    lh_u8_t checksum = cnor_fs_fat_lfn_checksum(entry);
    cnor_fs_fat_lfn_t state;
    lh_u16_t units[255];
    lh_usize_t count;
    for (size_t length = 1; length <= 255u; ++length)
    {
        unsigned records = (unsigned)(length + 12u) / 13u;
        for (size_t i = 0; i < length; ++i)
        {
            text[i] = (char)((i % 2u ? 'a' : 'A') + i % 26u);
        }
        text[length] = length % 2u ? '\0' : '/';
        text[length + 1u] = '\0';
        CHECK(!cnor_fs_fat_lfn_encode(text, (lh_u8_t)(records + 1u), checksum, record));
        cnor_fs_fat_lfn_reset(&state);
        for (unsigned i = records; i; --i)
        {
            CHECK(cnor_fs_fat_lfn_encode(text, (lh_u8_t)i, checksum, record));
            CHECK(!(record[0] & 0x40u) == (i != records));
            cnor_fs_fat_lfn_add(&state, record);
        }
        CHECK(cnor_fs_fat_lfn_extract(&state, entry, units, 255, &count) && count == length);
        for (size_t i = 0; i < length; ++i)
        {
            CHECK(units[i] == (lh_u16_t)text[i]);
        }
    }
    /* A surrogate pair can be divided between two records. */
    CHECK(cnor_fs_fat_lfn_encode("twelve bytes\xf0\x9f\x98\x80", 1, checksum, record));
    CHECK(record[0] == 1u && record[30] == 0x3du && record[31] == 0xd8u);
    CHECK(cnor_fs_fat_lfn_encode("twelve bytes\xf0\x9f\x98\x80", 2, checksum, record));
    CHECK(record[0] == 0x42u && record[1] == 0x00u && record[2] == 0xdeu && !record[3] &&
          !record[4] && record[5] == 0xffu && record[31] == 0xffu);
    return 0;
}

/**
 * @brief Run the selected case.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the case.
 * @return Zero for success.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    return !strcmp(argv[1], "alias")    ? test_alias()
           : !strcmp(argv[1], "encode") ? test_encode()
                                        : 2;
}
