/**
 * @file
 * @brief Hosted keypad normalization and queue boundary tests.
 */
#include "adapters/hardware/db2010/keypad/matrix.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_dev_input_t queue;
    cnor_dev_input_event_t slots[CNOR_DB2010_KEYPAD_EVENT_CAPACITY], event;
    lh_u8_t previous[] = {31, 31, 31, 31, 31}, rows[] = {31, 31, 31, 31, 31};
    lh_test_require(test, cnor_dev_input_init(&queue, slots, sizeof(slots) / sizeof(slots[0])));
    if (!strcmp(selected, "mapping"))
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
        for (lh_usize_t r = 0; r < sizeof(rows); ++r)
        {
            for (lh_usize_t c = 0; c < CNOR_DB2010_KEYPAD_COLUMN_COUNT; ++c)
            {
                rows[r] = (lh_u8_t)(31u & ~(1u << c));
                cnor_db2010_keypad_update(&queue, previous, rows, 31);
                if (expected[r][c] != CNOR_DEV_INPUT_KEY_UNKNOWN)
                {
                    lh_test_require(test,
                                    next(&queue, expected[r][c], CNOR_DEV_INPUT_ACTION_PRESS));
                }
                lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
                rows[r] = 31;
                cnor_db2010_keypad_update(&queue, previous, rows, 31);
                if (expected[r][c] != CNOR_DEV_INPUT_KEY_UNKNOWN)
                {
                    lh_test_require(test,
                                    next(&queue, expected[r][c], CNOR_DEV_INPUT_ACTION_RELEASE));
                }
                lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
            }
        }
    }
    else if (!strcmp(selected, "held"))
    {
        rows[4] = 29;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test, next(&queue, CNOR_DEV_INPUT_KEY_UP, CNOR_DEV_INPUT_ACTION_PRESS));
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(selected, "multiple"))
    {
        rows[1] = 29;
        rows[4] = 7;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test,
                        next(&queue, CNOR_DEV_INPUT_KEY_SOFT_RIGHT, CNOR_DEV_INPUT_ACTION_PRESS));
        lh_test_require(test, next(&queue, CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_PRESS));
        lh_test_require(test, next(&queue, CNOR_DEV_INPUT_KEY_RIGHT, CNOR_DEV_INPUT_ACTION_PRESS));
        rows[4] = 15;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test,
                        next(&queue, CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_RELEASE));
        lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(selected, "power"))
    {
        rows[0] = 30;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test, next(&queue, CNOR_DEV_INPUT_KEY_3, CNOR_DEV_INPUT_ACTION_PRESS));
        memset(rows, 30, sizeof(rows));
        cnor_db2010_keypad_update(&queue, previous, rows, 30);
        lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
        memset(rows, 31, sizeof(rows));
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test, next(&queue, CNOR_DEV_INPUT_KEY_3, CNOR_DEV_INPUT_ACTION_RELEASE));
        lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(selected, "unsupported"))
    {
        rows[0] = 15;
        rows[1] = 7;
        rows[2] = 15;
        rows[3] = 15;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(selected, "loss"))
    {
        lh_test_require(test, cnor_dev_input_init(&queue, slots, 1));
        rows[4] = 29;
        rows[1] = 29;
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_LOST);
        cnor_db2010_keypad_update(&queue, previous, rows, 31);
        lh_test_require(test, cnor_dev_input_poll(&queue, &event) == CNOR_DEV_INPUT_EMPTY);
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
    lh_test_entry_initializer("keypad", "mapping", run_case),
    lh_test_entry_initializer("keypad", "held", run_case),
    lh_test_entry_initializer("keypad", "multiple", run_case),
    lh_test_entry_initializer("keypad", "power", run_case),
    lh_test_entry_initializer("keypad", "unsupported", run_case),
    lh_test_entry_initializer("keypad", "loss", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
