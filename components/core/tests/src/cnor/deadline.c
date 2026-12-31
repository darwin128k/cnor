/**
 * @file
 * @brief Hosted deadline order, bounds and callback tests.
 */
#include "cnor/time/deadline.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
 * @brief Shared callback observations.
 */
struct cnor_test_deadline
{
    /**
     * @brief Borrowed deadline queue.
     */
    cnor_deadline_queue_t *queue;
    /**
     * @brief Last observed expiration time.
     */
    lh_u64_t now;
    /**
     * @brief Ordered callback identifiers.
     */
    unsigned order[3];
    /**
     * @brief Number of callbacks observed.
     */
    size_t count;
    /**
     * @brief Whether reentrant mutations were rejected.
     */
    lh_bool_t rejected;
};
/**
 * @brief Alias for deadline test observations.
 */
typedef struct cnor_test_deadline cnor_test_deadline_t;

/**
 * @brief Per-callback identity.
 */
struct cnor_test_alarm
{
    /**
     * @brief Shared observations.
     */
    cnor_test_deadline_t *state;
    /**
     * @brief Unique test identifier.
     */
    unsigned identifier;
};
/**
 * @brief Alias for the callback identity.
 */
typedef struct cnor_test_alarm cnor_test_alarm_t;

/**
 * @brief Observe one callback and verify queue reentrancy is forbidden.
 * @param[in,out] context Callback identity.
 * @param[in] now Delivered logical time.
 */
static void
record(void *context, lh_u64_t now)
{
    cnor_test_alarm_t *alarm = context;
    cnor_test_deadline_t *state = alarm->state;
    state->now = now;
    state->order[state->count++] = alarm->identifier;
    state->rejected = !cnor_deadline_schedule(state->queue, 1, record, context) &&
                      !cnor_deadline_cancel(state->queue, record, context) &&
                      !cnor_deadline_advance(state->queue, 1);
}

/**
 * @brief Execute the selected deadline test.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the selected case.
 * @return Zero for success, nonzero otherwise.
 */
int
main(int argc, char **argv)
{
    cnor_deadline_queue_t queue;
    cnor_deadline_slot_t slots[2];
    cnor_test_deadline_t state = {&queue, 0, {0}, 0, false};
    cnor_test_alarm_t first = {&state, 1};
    cnor_test_alarm_t second = {&state, 2};
    CHECK(argc == 2);
    CHECK(cnor_deadline_init(&queue, slots, 2, 10));
    if (!strcmp(argv[1], "exact"))
    {
        CHECK(cnor_deadline_schedule(&queue, 3, record, &first));
        CHECK(cnor_deadline_advance(&queue, 2) && !state.count);
        CHECK(cnor_deadline_advance(&queue, 1) && state.count == 1 && state.now == 13);
        CHECK(cnor_deadline_advance(&queue, 5) && state.count == 1);
    }
    else if (!strcmp(argv[1], "order") || !strcmp(argv[1], "tie"))
    {
        lh_bool_t tie = !strcmp(argv[1], "tie");
        CHECK(cnor_deadline_schedule(&queue, 5, record, &first));
        CHECK(cnor_deadline_schedule(&queue, tie ? 5 : 2, record, &second));
        CHECK(cnor_deadline_advance(&queue, 5) && state.count == 2);
        CHECK(state.order[0] == (tie ? 1u : 2u) && state.order[1] == (tie ? 2u : 1u));
    }
    else if (!strcmp(argv[1], "cancel"))
    {
        CHECK(cnor_deadline_schedule(&queue, 2, record, &first));
        CHECK(cnor_deadline_cancel(&queue, record, &first));
        CHECK(!cnor_deadline_cancel(&queue, record, &first));
        CHECK(cnor_deadline_advance(&queue, 2) && !state.count);
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        CHECK(cnor_deadline_schedule(&queue, 1, record, &first));
        CHECK(!cnor_deadline_schedule(&queue, 2, record, &first));
        CHECK(cnor_deadline_schedule(&queue, 2, record, &second));
        CHECK(!cnor_deadline_schedule(&queue, 1, record, NULL));
        CHECK(cnor_deadline_cancel(&queue, record, &first));
        CHECK(cnor_deadline_schedule(&queue, 1, record, &first));
    }
    else if (!strcmp(argv[1], "overflow"))
    {
        CHECK(cnor_deadline_init(&queue, slots, 2, UINT64_MAX - 1u));
        CHECK(!cnor_deadline_schedule(&queue, 2, record, &first));
        CHECK(!cnor_deadline_advance(&queue, 2));
        CHECK(cnor_deadline_schedule(&queue, 1, record, &first));
        CHECK(cnor_deadline_advance(&queue, 1) && state.now == UINT64_MAX);
        CHECK(!cnor_deadline_advance(&queue, 1));
    }
    else if (!strcmp(argv[1], "reentrant"))
    {
        CHECK(cnor_deadline_schedule(&queue, 1, record, &first));
        CHECK(cnor_deadline_advance(&queue, 1) && state.rejected && !queue.dispatching);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_deadline_init(&queue, slots, 0, 0));
        CHECK(!cnor_deadline_schedule(&queue, 0, record, &first));
        CHECK(!cnor_deadline_schedule(&queue, 1, NULL, NULL));
        CHECK(!cnor_deadline_advance(&queue, 0));
    }
    else
    {
        return 2;
    }
    return 0;
}
