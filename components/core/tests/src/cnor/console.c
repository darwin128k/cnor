/**
 * @file
 * @brief Hosted console input order, loss and boundary tests.
 */
#include "cnor/console/input.h"
#include "cnor/console/reader.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Fail the current test if a condition is false.
 * @param[in] condition Assertion expression.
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
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    char slots[4];
    char data[8];
    lh_usize_t size = 99;
    cnor_console_input_t input;
    if (argc != 2 || !cnor_console_input_init(&input, slots, sizeof(slots)))
    {
        return 2;
    }
    if (!strcmp(argv[1], "invalid"))
    {
        cnor_console_input_t blank = {0};
        CHECK(!cnor_console_input_init(NULL, slots, sizeof(slots)));
        CHECK(!cnor_console_input_init(&input, NULL, sizeof(slots)));
        CHECK(!cnor_console_input_init(&input, slots, 0));
        CHECK(!cnor_console_input_push(NULL, 'a') && !cnor_console_input_push(&blank, 'a'));
        CHECK(!cnor_console_input_lose(NULL) && !cnor_console_input_lose(&blank));
        CHECK(!cnor_console_input_ready(NULL) && !cnor_console_input_ready(&blank));
        CHECK(cnor_console_input_push(&input, 'a'));
        CHECK(cnor_console_input_read(NULL, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_INVALID);
        CHECK(cnor_console_input_read(&blank, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_INVALID);
        CHECK(cnor_console_input_read(&input, NULL, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_INVALID);
        CHECK(cnor_console_input_read(&input, data, 0, &size) == CNOR_CONSOLE_READER_INVALID);
        CHECK(cnor_console_input_read(&input, data, sizeof(data), NULL) ==
              CNOR_CONSOLE_READER_INVALID);
        CHECK(size == 99 && cnor_console_input_ready(&input));
    }
    else if (!strcmp(argv[1], "empty"))
    {
        CHECK(!cnor_console_input_ready(&input));
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_EMPTY);
        CHECK(size == 0);
    }
    else if (!strcmp(argv[1], "order"))
    {
        /* Every byte value is data, a zero included. */
        CHECK(cnor_console_input_push(&input, 'a') && cnor_console_input_push(&input, '\0') &&
              cnor_console_input_push(&input, (char)0xFF));
        CHECK(cnor_console_input_ready(&input));
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_DATA);
        CHECK(size == 3 && !memcmp(data, "a\0\xFF", 3));
        CHECK(!cnor_console_input_ready(&input));
    }
    else if (!strcmp(argv[1], "wrap"))
    {
        CHECK(cnor_console_input_push(&input, 'a') && cnor_console_input_push(&input, 'b') &&
              cnor_console_input_push(&input, 'c'));
        CHECK(cnor_console_input_read(&input, data, 2, &size) == CNOR_CONSOLE_READER_DATA);
        CHECK(size == 2 && !memcmp(data, "ab", 2));
        CHECK(cnor_console_input_push(&input, 'd') && cnor_console_input_push(&input, 'e') &&
              cnor_console_input_push(&input, 'f'));
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_DATA);
        CHECK(size == 4 && !memcmp(data, "cdef", 4));
    }
    else if (!strcmp(argv[1], "overflow"))
    {
        CHECK(cnor_console_input_push(&input, 'a') && cnor_console_input_push(&input, 'b') &&
              cnor_console_input_push(&input, 'c') && cnor_console_input_push(&input, 'd'));
        CHECK(!cnor_console_input_push(&input, 'e'));
        CHECK(cnor_console_input_read(&input, data, 3, &size) == CNOR_CONSOLE_READER_DATA);
        CHECK(size == 3 && !memcmp(data, "abc", 3));
        /* Nothing may close the gap before the reader has seen it. */
        CHECK(!cnor_console_input_push(&input, 'f'));
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_DATA);
        CHECK(size == 1 && data[0] == 'd' && cnor_console_input_ready(&input));
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_LOST);
        CHECK(size == 0 && !cnor_console_input_ready(&input));
        CHECK(cnor_console_input_push(&input, 'g'));
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_DATA);
        CHECK(size == 1 && data[0] == 'g');
    }
    else if (!strcmp(argv[1], "lose"))
    {
        CHECK(cnor_console_input_push(&input, 'a') && cnor_console_input_lose(&input) &&
              cnor_console_input_lose(&input));
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_DATA);
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_LOST);
        CHECK(cnor_console_input_read(&input, data, sizeof(data), &size) ==
              CNOR_CONSOLE_READER_EMPTY);
    }
    else if (!strcmp(argv[1], "reader"))
    {
        cnor_console_reader_t reader = {provide, &input};
        CHECK(cnor_console_input_push(&input, 'a'));
        CHECK(reader.read(reader.context, data, sizeof(data), &size) == CNOR_CONSOLE_READER_DATA);
        CHECK(size == 1 && data[0] == 'a');
    }
    else
    {
        return 2;
    }
    return 0;
}
