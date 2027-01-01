/**
 * @file
 * @brief Verify generated short names and the records of long ones.
 */
#include "cnor/fs/fat/alias.h"
#include "cnor/fs/fat/lfn.h"
#include "cnor/fs/fat/lfn/encode.h"
#include "cnor/test/list.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Derive and number the alias of a name.
 * @param[in,out] test Running test.
 * @param[in] text Name.
 * @param[in] number Number of the alias.
 * @param[in] expected Eleven padded bytes.
 */
static void
alias_is(lh_test_t *test, const char *text, lh_u32_t number, const char *expected)
{
    cnor_fs_fat_name_t name;
    lh_u8_t basis[11], alias[11];
    lh_test_require(test, cnor_fs_fat_name_parse(&text, &name));
    cnor_fs_fat_alias_derive(&name, basis);
    cnor_fs_fat_alias_number(basis, number, alias);
    lh_test_require(test, !memcmp(alias, expected, sizeof(alias)));
    lh_test_require(test, cnor_fs_fat_alias_recognize(basis, alias) == number);
    alias[10] ^= 1u;
    lh_test_require(test, !cnor_fs_fat_alias_recognize(basis, alias));
}

/**
 * @brief Compare aliases with the ones that other systems generate.
 * @param[in,out] test Running test.
 */
static void
test_alias(lh_test_t *test)
{
    static const char *const foreign[] = {"MYNOT   TXT", "MYNOT~  TXT", "MYNOTE~0TXT",
                                          "MYNOT~01TXT", "MYNO~1  TXT", "MYNOTE~ATXT",
                                          "OTHERN~1TXT"};
    lh_u8_t basis[11];
    memcpy(basis, "MYNOTESOTXT", sizeof(basis));
    alias_is(test, "my notes of today.txt", 1, "MYNOTE~1TXT");
    alias_is(test, "my notes of today.txt", 12, "MYNOT~12TXT");
    alias_is(test, "my notes of today.txt", 99999, "MY~99999TXT");
    alias_is(test, "a+b", 1, "A_B~1      ");
    alias_is(test, "archive.tar.gz", 9, "ARCHIV~9GZ ");
    alias_is(test, "page.html", 10, "PAGE~10 HTM");
    alias_is(test, ".config", 1, "CONFIG~1   ");
    alias_is(test, " .x", 1, "_~1     X  ");
    alias_is(test, "\xd0\xb4\xd0\xb0.txt", 1, "__~1    TXT");
    for (lh_usize_t i = 0; i < sizeof(foreign) / sizeof(foreign[0]); ++i)
    {
        lh_test_require(test, !cnor_fs_fat_alias_recognize(basis, (const lh_u8_t *)foreign[i]));
    }
}

/**
 * @brief Encode names of every length and read them back with the decoder.
 * @param[in,out] test Running test.
 */
static void
test_encode(lh_test_t *test)
{
    char text[260];
    lh_u8_t entry[32] = "ALIAS~1 TXT", record[32];
    lh_u8_t checksum = cnor_fs_fat_lfn_checksum(entry);
    cnor_fs_fat_lfn_t state;
    lh_u16_t units[255];
    lh_usize_t count;
    for (lh_usize_t length = 1; length <= 255u; ++length)
    {
        unsigned records = (unsigned)(length + 12u) / 13u;
        for (lh_usize_t i = 0; i < length; ++i)
        {
            text[i] = (char)((i % 2u ? 'a' : 'A') + i % 26u);
        }
        text[length] = length % 2u ? '\0' : '/';
        text[length + 1u] = '\0';
        lh_test_require(test,
                        !cnor_fs_fat_lfn_encode(text, (lh_u8_t)(records + 1u), checksum, record));
        cnor_fs_fat_lfn_reset(&state);
        for (unsigned i = records; i; --i)
        {
            lh_test_require(test, cnor_fs_fat_lfn_encode(text, (lh_u8_t)i, checksum, record));
            lh_test_require(test, !(record[0] & 0x40u) == (i != records));
            cnor_fs_fat_lfn_add(&state, record);
        }
        lh_test_require(test, cnor_fs_fat_lfn_extract(&state, entry, units, 255, &count) &&
                                  count == length);
        for (lh_usize_t i = 0; i < length; ++i)
        {
            lh_test_require(test, units[i] == (lh_u16_t)text[i]);
        }
    }
    /* A surrogate pair can be divided between two records. */
    lh_test_require(test,
                    cnor_fs_fat_lfn_encode("twelve bytes\xf0\x9f\x98\x80", 1, checksum, record));
    lh_test_require(test, record[0] == 1u && record[30] == 0x3du && record[31] == 0xd8u);
    lh_test_require(test,
                    cnor_fs_fat_lfn_encode("twelve bytes\xf0\x9f\x98\x80", 2, checksum, record));
    lh_test_require(test, record[0] == 0x42u && record[1] == 0x00u && record[2] == 0xdeu &&
                              !record[3] && !record[4] && record[5] == 0xffu &&
                              record[31] == 0xffu);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.fat_alias", "alias", test_alias),
    lh_test_entry_initializer("fs.fat_alias", "encode", test_encode),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
