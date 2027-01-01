/**
 * @file
 * @brief Tests of the string functions that the tests use without a C library.
 */
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Check contents, neighbours and the returned beginning of the memory functions.
 * @param[in,out] test Running test.
 */
static void
test_memory(lh_test_t *test)
{
    char text[12] = "abcdefghij";
    char copy[12] = "..........";
    lh_test_check(test, memcpy(copy + 1, text, 8) == copy + 1);
    lh_test_check(test, !strcmp(copy, ".abcdefgh."));
    lh_test_check(test, memset(copy + 2, 'x', 5) == copy + 2);
    lh_test_check(test, !strcmp(copy, ".axxxxxgh."));
    lh_test_check(test, memmove(text + 2, text, 8) == text + 2);
    lh_test_check(test, !strcmp(text, "ababcdefgh"));
    lh_test_check(test, memmove(text, text + 2, 8) == text);
    lh_test_check(test, !strcmp(text, "abcdefghgh"));
    lh_test_check(test, memcpy(copy, text, 0) == copy && memmove(copy, text, 0) == copy &&
                            memset(copy, 0, 0) == copy && copy[0] == '.');
    lh_test_check(test, !memcmp("abc", "abd", 2) && !memcmp("a", "b", 0));
    lh_test_check(test, memcmp("abc", "abd", 3) < 0 && memcmp("\xff", "a", 1) > 0);
}

/**
 * @brief Check the functions for terminated texts.
 * @param[in,out] test Running test.
 */
static void
test_text(lh_test_t *test)
{
    char text[8] = "1234567";
    const char *line = "one two two";
    lh_test_check(test, strlen("") == 0 && strlen(text) == 7);
    lh_test_check(test, strcpy(text, "abc") == text && !memcmp(text,
                                                               "abc\0"
                                                               "567",
                                                               8));
    lh_test_check(test, !strcmp("", "") && strcmp("a", "ab") < 0 && strcmp("ab", "a") > 0);
    lh_test_check(test, strcmp("b", "ab") > 0 && strcmp("\xff", "a") > 0);
    lh_test_check(test, !strncmp("abc", "abd", 2) && strncmp("abc", "abd", 3) < 0);
    lh_test_check(test, !strncmp("a\0b", "a\0c", 3) && !strncmp("a", "b", 0));
    lh_test_check(test, strstr(line, "two") == line + 4 && strstr(line, "") == line);
    lh_test_check(test, !strstr(line, "twos") && !strstr("", "a"));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("test.string", "memory", test_memory),
    lh_test_entry_initializer("test.string", "text", test_text),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
