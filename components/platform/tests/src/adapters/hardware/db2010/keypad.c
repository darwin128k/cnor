/**
 * @file
 * @brief Hosted keypad normalization and queue boundary tests.
 */
#include "adapters/hardware/db2010/keypad/matrix.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Return a failing test result with the failed expression.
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
 * @brief Check one expected normalized transition.
 * @param[in,out] queue Initialized input queue.
 * @param[in] key Expected key identity.
 * @param[in] action Expected direction.
 * @return true for an exact match.
 */
static lh_bool_t
next(cnor_dev_input_t *queue, cnor_dev_input_key_t key, cnor_dev_input_action_t action)
{
    cnor_dev_input_event_t event;
    return cnor_dev_input_poll(queue, &event) == CNOR_DEV_INPUT_EVENT && event.key == key &&
           event.action == action;
}

/**
 * @brief Execute a selected keypad test without a hardware dependency.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown test.
 */
int
main(int argc, char **argv)
{
    cnor_dev_input_t queue;
    cnor_dev_input_event_t slots[CNOR_DB2010_KEYPAD_EVENT_CAPACITY], event;
    uint8_t previous[] = {31, 31, 31, 31, 31}, rows[] = {31, 31, 31, 31, 31};
    CHECK(argc == 2);
    CHECK(cnor_dev_input_init(&queue, slots, sizeof(slots) / sizeof(slots[0])));
    if (!strcmp(argv[1], "mapping"))
    {
        const cnor_dev_input_key_t expected[][5] = {
            {CNOR_DEV_INPUT_KEY_3, CNOR_DEV_INPUT_KEY_6, CNOR_DEV_INPUT_KEY_9,
             CNOR_DEV_INPUT_KEY_HASH, CNOR_DEV_INPUT_KEY_UNKNOWN},
            {CNOR_DEV_INPUT_KEY_SOFT_LEFT, CNOR_DEV_INPUT_KEY_SOFT_RIGHT, CNOR_DEV_INPUT_KEY_BACK,
             CNOR_DEV_INPUT_KEY_UNKNOWN, CNOR_DEV_INPUT_KEY_UNKNOWN},
            {CNOR_DEV_INPUT_KEY_2, CNOR_DEV_INPUT_KEY_5, CNOR_DEV_INPUT_KEY_8, CNOR_DEV_INPUT_KEY_0,
             CNOR_DEV_INPUT_KEY_UNKNOWN},
            {CNOR_DEV_INPUT_KEY_1, CNOR_DEV_INPUT_KEY_4, CNOR_DEV_INPUT_KEY_7,
             CNOR_DEV_INPUT_KEY_STAR, CNOR_DEV_INPUT_KEY_UNKNOWN},
            {CNOR_DEV_INPUT_KEY_DOWN, CNOR_DEV_INPUT_KEY_UP, CNOR_DEV_INPUT_KEY_LEFT,
             CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_KEY_RIGHT}};
        for (size_t r = 0; r < sizeof(rows); ++r)
        {
            for (size_t c = 0; c < CNOR_DB2010_KEYPAD_COLUMN_COUNT; ++c)
            {
                rows[r] = (uint8_t)(31u & ~(1u << c));
                cnor_db2010_keypad_update(&queue, previous, rows, 31);
                if (expected[r][c] != CNOR_DEV_INPUT_KEY_UNKNOWN)
                {
                    CHECK(next(&queue, expected[r][c], CNOR_DEV_INPUT_ACTION_PRESS));
                }
                CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
                rows[r] = 31;
                cnor_db2010_keypad_update(&queue, previous, rows, 31);
                if (expected[r][c] != CNOR_DEV_INPUT_KEY_UNKNOWN)
                {
                    CHECK(next(&queue, expected[r][c], CNOR_DEV_INPUT_ACTION_RELEASE));
                }
                CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
            }
        }
    }
    else if (!strcmp(argv[1], "held"))
    {
        rows[4] = 29;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(next(&queue, CNOR_DEV_INPUT_KEY_UP, CNOR_DEV_INPUT_ACTION_PRESS));
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(argv[1], "multiple"))
    {
        rows[1] = 29;
        rows[4] = 7;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(next(&queue, CNOR_DEV_INPUT_KEY_SOFT_RIGHT, CNOR_DEV_INPUT_ACTION_PRESS));
        CHECK(next(&queue, CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_PRESS));
        CHECK(next(&queue, CNOR_DEV_INPUT_KEY_RIGHT, CNOR_DEV_INPUT_ACTION_PRESS));
        rows[4] = 15;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(next(&queue, CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_RELEASE));
        CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(argv[1], "power"))
    {
        rows[0] = 30;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(next(&queue, CNOR_DEV_INPUT_KEY_3, CNOR_DEV_INPUT_ACTION_PRESS));
        memset(rows, 30, sizeof(rows));
        cnor_db2010_keypad_update(&queue, previous, rows, 30);
        CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
        memset(rows, 31, sizeof(rows));
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(next(&queue, CNOR_DEV_INPUT_KEY_3, CNOR_DEV_INPUT_ACTION_RELEASE));
        CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(argv[1], "unsupported"))
    {
        rows[0] = 15;
        rows[1] = 7;
        rows[2] = 15;
        rows[3] = 15;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(argv[1], "loss"))
    {
        CHECK(cnor_dev_input_init(&queue, slots, 1));
        rows[4] = 29;
        rows[1] = 29;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_LOST);
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        CHECK(cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else
    {
        return 2;
    }
    return 0;
}
