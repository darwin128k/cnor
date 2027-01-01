/**
 * @file
 * @brief Hosted input queue ownership, FIFO and overflow tests.
 */
#include "cnor/dev/input.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <stdint.h>
#include <string.h>

/**
 * @brief Execute the selected key queue test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_dev_input_t input;
    cnor_dev_input_event_t slots[2],
        result = {CNOR_DEV_INPUT_KEY_BACK, CNOR_DEV_INPUT_ACTION_REPEAT};
    cnor_dev_input_event_t event = {CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_PRESS};
    lh_test_require(test, cnor_dev_input_init(&input, slots, 2));
    if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_dev_input_init(NULL, slots, 2));
        lh_test_require(test, !cnor_dev_input_init(&input, NULL, 2));
        lh_test_require(test, !cnor_dev_input_init(&input, slots, 0));
        lh_test_require(test, !cnor_dev_input_init(&input, slots, SIZE_MAX));
        lh_test_require(test, !cnor_dev_input_push(NULL, &event));
        lh_test_require(test, !cnor_dev_input_push(&input, NULL));
        event.key = CNOR_DEV_INPUT_KEY_UNKNOWN;
        lh_test_require(test, !cnor_dev_input_push(&input, &event));
        event.key = CNOR_DEV_INPUT_KEY_COUNT;
        lh_test_require(test, !cnor_dev_input_push(&input, &event));
        event.key = CNOR_DEV_INPUT_KEY_ENTER;
        event.action = (cnor_dev_input_action_t)0;
        lh_test_require(test, !cnor_dev_input_push(&input, &event));
        lh_test_require(test, cnor_dev_input_poll(NULL, &result) == CNOR_DEV_INPUT_INVALID);
        lh_test_require(test, cnor_dev_input_poll(&input, NULL) == CNOR_DEV_INPUT_INVALID);
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
        lh_test_require(test, result.key == CNOR_DEV_INPUT_KEY_BACK &&
                                  result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
    }
    else if (!strcmp(selected, "empty"))
    {
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
        lh_test_require(test, result.key == CNOR_DEV_INPUT_KEY_BACK &&
                                  result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
    }
    else if (!strcmp(selected, "fifo"))
    {
        lh_test_require(test, cnor_dev_input_push(&input, &event));
        event.action = CNOR_DEV_INPUT_ACTION_REPEAT;
        lh_test_require(test, cnor_dev_input_push(&input, &event));
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        lh_test_require(test, result.key == CNOR_DEV_INPUT_KEY_ENTER &&
                                  result.action == CNOR_DEV_INPUT_ACTION_PRESS);
        event.action = CNOR_DEV_INPUT_ACTION_RELEASE;
        lh_test_require(test, cnor_dev_input_push(&input, &event));
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        lh_test_require(test, result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        lh_test_require(test, result.action == CNOR_DEV_INPUT_ACTION_RELEASE);
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(selected, "loss"))
    {
        lh_test_require(test, cnor_dev_input_push(&input, &event));
        event.key = CNOR_DEV_INPUT_KEY_UP;
        lh_test_require(test, cnor_dev_input_push(&input, &event));
        event.action = CNOR_DEV_INPUT_ACTION_RELEASE;
        lh_test_require(test, !cnor_dev_input_push(&input, &event));
        lh_test_require(test, !cnor_dev_input_push(&input, &event));
        lh_test_require(test, cnor_dev_input_poll(&input, NULL) == CNOR_DEV_INPUT_INVALID);
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_LOST);
        lh_test_require(test, result.key == CNOR_DEV_INPUT_KEY_BACK &&
                                  result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
        event.key = CNOR_DEV_INPUT_KEY_DOWN;
        event.action = CNOR_DEV_INPUT_ACTION_PRESS;
        lh_test_require(test, cnor_dev_input_push(&input, &event));
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        lh_test_require(test, result.key == CNOR_DEV_INPUT_KEY_DOWN &&
                                  result.action == CNOR_DEV_INPUT_ACTION_PRESS);
    }
    else if (!strcmp(selected, "independent"))
    {
        cnor_dev_input_t other;
        cnor_dev_input_event_t other_slot;
        lh_test_require(test, cnor_dev_input_init(&other, &other_slot, 1));
        lh_test_require(test, cnor_dev_input_push(&input, &event));
        lh_test_require(test, cnor_dev_input_poll(&other, &result) == CNOR_DEV_INPUT_EMPTY);
        lh_test_require(test, cnor_dev_input_push(&other, &event));
        lh_test_require(test, !cnor_dev_input_push(&other, &event));
        lh_test_require(test, cnor_dev_input_poll(&other, &result) == CNOR_DEV_INPUT_LOST);
        lh_test_require(test, cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        lh_test_require(test, result.key == CNOR_DEV_INPUT_KEY_ENTER &&
                                  result.action == CNOR_DEV_INPUT_ACTION_PRESS);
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
    lh_test_entry_initializer("dev.input", "invalid", run_case),
    lh_test_entry_initializer("dev.input", "empty", run_case),
    lh_test_entry_initializer("dev.input", "fifo", run_case),
    lh_test_entry_initializer("dev.input", "loss", run_case),
    lh_test_entry_initializer("dev.input", "independent", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
