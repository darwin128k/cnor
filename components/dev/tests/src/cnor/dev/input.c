/**
 * @file
 * @brief Hosted input queue ownership, FIFO and overflow tests.
 */
#include "cnor/dev/input.h"
#include <stdint.h>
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
 * @brief Execute the selected key queue test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_dev_input_t input;
    cnor_dev_input_event_t slots[2],
        result = {CNOR_DEV_INPUT_KEY_BACK, CNOR_DEV_INPUT_ACTION_REPEAT};
    cnor_dev_input_event_t event = {CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_PRESS};
    CHECK(argc == 2);
    CHECK(cnor_dev_input_init(&input, slots, 2));
    if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_dev_input_init(NULL, slots, 2));
        CHECK(!cnor_dev_input_init(&input, NULL, 2));
        CHECK(!cnor_dev_input_init(&input, slots, 0));
        CHECK(!cnor_dev_input_init(&input, slots, SIZE_MAX));
        CHECK(!cnor_dev_input_push(NULL, &event));
        CHECK(!cnor_dev_input_push(&input, NULL));
        event.key = CNOR_DEV_INPUT_KEY_UNKNOWN;
        CHECK(!cnor_dev_input_push(&input, &event));
        event.key = CNOR_DEV_INPUT_KEY_COUNT;
        CHECK(!cnor_dev_input_push(&input, &event));
        event.key = CNOR_DEV_INPUT_KEY_ENTER;
        event.action = (cnor_dev_input_action_t)0;
        CHECK(!cnor_dev_input_push(&input, &event));
        CHECK(cnor_dev_input_poll(NULL, &result) == CNOR_DEV_INPUT_INVALID);
        CHECK(cnor_dev_input_poll(&input, NULL) == CNOR_DEV_INPUT_INVALID);
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
        CHECK(result.key == CNOR_DEV_INPUT_KEY_BACK &&
              result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
    }
    else if (!strcmp(argv[1], "empty"))
    {
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
        CHECK(result.key == CNOR_DEV_INPUT_KEY_BACK &&
              result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
    }
    else if (!strcmp(argv[1], "fifo"))
    {
        CHECK(cnor_dev_input_push(&input, &event));
        event.action = CNOR_DEV_INPUT_ACTION_REPEAT;
        CHECK(cnor_dev_input_push(&input, &event));
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        CHECK(result.key == CNOR_DEV_INPUT_KEY_ENTER &&
              result.action == CNOR_DEV_INPUT_ACTION_PRESS);
        event.action = CNOR_DEV_INPUT_ACTION_RELEASE;
        CHECK(cnor_dev_input_push(&input, &event));
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        CHECK(result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        CHECK(result.action == CNOR_DEV_INPUT_ACTION_RELEASE);
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
    }
    else if (!strcmp(argv[1], "loss"))
    {
        CHECK(cnor_dev_input_push(&input, &event));
        event.key = CNOR_DEV_INPUT_KEY_UP;
        CHECK(cnor_dev_input_push(&input, &event));
        event.action = CNOR_DEV_INPUT_ACTION_RELEASE;
        CHECK(!cnor_dev_input_push(&input, &event));
        CHECK(!cnor_dev_input_push(&input, &event));
        CHECK(cnor_dev_input_poll(&input, NULL) == CNOR_DEV_INPUT_INVALID);
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_LOST);
        CHECK(result.key == CNOR_DEV_INPUT_KEY_BACK &&
              result.action == CNOR_DEV_INPUT_ACTION_REPEAT);
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EMPTY);
        event.key = CNOR_DEV_INPUT_KEY_DOWN;
        event.action = CNOR_DEV_INPUT_ACTION_PRESS;
        CHECK(cnor_dev_input_push(&input, &event));
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        CHECK(result.key == CNOR_DEV_INPUT_KEY_DOWN &&
              result.action == CNOR_DEV_INPUT_ACTION_PRESS);
    }
    else if (!strcmp(argv[1], "independent"))
    {
        cnor_dev_input_t other;
        cnor_dev_input_event_t other_slot;
        CHECK(cnor_dev_input_init(&other, &other_slot, 1));
        CHECK(cnor_dev_input_push(&input, &event));
        CHECK(cnor_dev_input_poll(&other, &result) == CNOR_DEV_INPUT_EMPTY);
        CHECK(cnor_dev_input_push(&other, &event));
        CHECK(!cnor_dev_input_push(&other, &event));
        CHECK(cnor_dev_input_poll(&other, &result) == CNOR_DEV_INPUT_LOST);
        CHECK(cnor_dev_input_poll(&input, &result) == CNOR_DEV_INPUT_EVENT);
        CHECK(result.key == CNOR_DEV_INPUT_KEY_ENTER &&
              result.action == CNOR_DEV_INPUT_ACTION_PRESS);
    }
    else
    {
        return 2;
    }
    return 0;
}
