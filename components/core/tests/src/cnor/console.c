/**
 * @file
 * @brief Hosted console input order, loss and boundary tests.
 */
#include "cnor/console/input.h"
#include "cnor/console/reader.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Provider callback over an unshared queue.
 * @param[in,out] context Initialized queue.
 * @param[out] data Writable buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Number of delivered bytes.
 * @return Status of the queue.
 */
static cnor_console_reader_status_t
provide(void *context, char *data, lh_usize_t capacity, lh_usize_t *size)
{
    return cnor_console_input_read(context, data, capacity, size);
}

/**
 * @brief Execute the selected console input test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    char slots[4];
    char data[8];
    lh_usize_t size = 99;
    cnor_console_input_t input;
    lh_test_require(test, cnor_console_input_init(&input, slots, sizeof(slots)));
    if (!strcmp(selected, "invalid"))
    {
        cnor_console_input_t blank = {0};
        lh_test_require(test, !cnor_console_input_init(NULL, slots, sizeof(slots)));
        lh_test_require(test, !cnor_console_input_init(&input, NULL, sizeof(slots)));
        lh_test_require(test, !cnor_console_input_init(&input, slots, 0));
        lh_test_require(test, !cnor_console_input_push(NULL, 'a') &&
                                  !cnor_console_input_push(&blank, 'a'));
        lh_test_require(test, !cnor_console_input_lose(NULL) && !cnor_console_input_lose(&blank));
        lh_test_require(test, !cnor_console_input_ready(NULL) && !cnor_console_input_ready(&blank));
        lh_test_require(test, cnor_console_input_push(&input, 'a'));
        lh_test_require(test, cnor_console_input_read(NULL, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_INVALID);
        lh_test_require(test, cnor_console_input_read(&blank, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_INVALID);
        lh_test_require(test, cnor_console_input_read(&input, NULL, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_INVALID);
        lh_test_require(test, cnor_console_input_read(&input, data, 0, &size) ==
                                  CNOR_CONSOLE_READER_INVALID);
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), NULL) ==
                                  CNOR_CONSOLE_READER_INVALID);
        lh_test_require(test, size == 99 && cnor_console_input_ready(&input));
    }
    else if (!strcmp(selected, "empty"))
    {
        lh_test_require(test, !cnor_console_input_ready(&input));
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_EMPTY);
        lh_test_require(test, size == 0);
    }
    else if (!strcmp(selected, "order"))
    {
        /* Every byte value is data, a zero included. */
        lh_test_require(test, cnor_console_input_push(&input, 'a') &&
                                  cnor_console_input_push(&input, '\0') &&
                                  cnor_console_input_push(&input, (char)0xFF));
        lh_test_require(test, cnor_console_input_ready(&input));
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, size == 3 && !memcmp(data, "a\0\xFF", 3));
        lh_test_require(test, !cnor_console_input_ready(&input));
    }
    else if (!strcmp(selected, "wrap"))
    {
        lh_test_require(test, cnor_console_input_push(&input, 'a') &&
                                  cnor_console_input_push(&input, 'b') &&
                                  cnor_console_input_push(&input, 'c'));
        lh_test_require(test, cnor_console_input_read(&input, data, 2, &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, size == 2 && !memcmp(data, "ab", 2));
        lh_test_require(test, cnor_console_input_push(&input, 'd') &&
                                  cnor_console_input_push(&input, 'e') &&
                                  cnor_console_input_push(&input, 'f'));
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, size == 4 && !memcmp(data, "cdef", 4));
    }
    else if (!strcmp(selected, "overflow"))
    {
        lh_test_require(
            test, cnor_console_input_push(&input, 'a') && cnor_console_input_push(&input, 'b') &&
                      cnor_console_input_push(&input, 'c') && cnor_console_input_push(&input, 'd'));
        lh_test_require(test, !cnor_console_input_push(&input, 'e'));
        lh_test_require(test, cnor_console_input_read(&input, data, 3, &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, size == 3 && !memcmp(data, "abc", 3));
        /* Nothing may close the gap before the reader has seen it. */
        lh_test_require(test, !cnor_console_input_push(&input, 'f'));
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, size == 1 && data[0] == 'd' && cnor_console_input_ready(&input));
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_LOST);
        lh_test_require(test, size == 0 && !cnor_console_input_ready(&input));
        lh_test_require(test, cnor_console_input_push(&input, 'g'));
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, size == 1 && data[0] == 'g');
    }
    else if (!strcmp(selected, "lose"))
    {
        lh_test_require(test, cnor_console_input_push(&input, 'a') &&
                                  cnor_console_input_lose(&input) &&
                                  cnor_console_input_lose(&input));
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_LOST);
        lh_test_require(test, cnor_console_input_read(&input, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_EMPTY);
    }
    else if (!strcmp(selected, "reader"))
    {
        cnor_console_reader_t reader = {provide, &input};
        lh_test_require(test, cnor_console_input_push(&input, 'a'));
        lh_test_require(test, reader.read(reader.context, data, sizeof(data), &size) ==
                                  CNOR_CONSOLE_READER_DATA);
        lh_test_require(test, size == 1 && data[0] == 'a');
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
    lh_test_entry_initializer("console", "invalid", run_case),
    lh_test_entry_initializer("console", "empty", run_case),
    lh_test_entry_initializer("console", "order", run_case),
    lh_test_entry_initializer("console", "wrap", run_case),
    lh_test_entry_initializer("console", "overflow", run_case),
    lh_test_entry_initializer("console", "lose", run_case),
    lh_test_entry_initializer("console", "reader", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
