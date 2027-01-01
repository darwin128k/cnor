/**
 * @file
 * @brief Hosted deadline order, bounds and callback tests.
 */
#include "cnor/time/deadline.h"
#include "cnor/test/list.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
    lh_usize_t count;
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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_deadline_queue_t queue;
    cnor_deadline_slot_t slots[2];
    cnor_test_deadline_t state = {&queue, 0, {0}, 0, false};
    cnor_test_alarm_t first = {&state, 1};
    cnor_test_alarm_t second = {&state, 2};
    lh_test_require(test, cnor_deadline_init(&queue, slots, 2, 10));
    if (!strcmp(selected, "exact"))
    {
        lh_test_require(test, cnor_deadline_schedule(&queue, 3, record, &first));
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && !state.count);
        lh_test_require(test,
                        cnor_deadline_advance(&queue, 1) && state.count == 1 && state.now == 13);
        lh_test_require(test, cnor_deadline_advance(&queue, 5) && state.count == 1);
    }
    else if (!strcmp(selected, "order") || !strcmp(selected, "tie"))
    {
        lh_bool_t tie = !strcmp(selected, "tie");
        lh_test_require(test, cnor_deadline_schedule(&queue, 5, record, &first));
        lh_test_require(test, cnor_deadline_schedule(&queue, tie ? 5 : 2, record, &second));
        lh_test_require(test, cnor_deadline_advance(&queue, 5) && state.count == 2);
        lh_test_require(test,
                        state.order[0] == (tie ? 1u : 2u) && state.order[1] == (tie ? 2u : 1u));
    }
    else if (!strcmp(selected, "cancel"))
    {
        lh_test_require(test, cnor_deadline_schedule(&queue, 2, record, &first));
        lh_test_require(test, cnor_deadline_cancel(&queue, record, &first));
        lh_test_require(test, !cnor_deadline_cancel(&queue, record, &first));
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && !state.count);
    }
    else if (!strcmp(selected, "capacity"))
    {
        lh_test_require(test, cnor_deadline_schedule(&queue, 1, record, &first));
        lh_test_require(test, !cnor_deadline_schedule(&queue, 2, record, &first));
        lh_test_require(test, cnor_deadline_schedule(&queue, 2, record, &second));
        lh_test_require(test, !cnor_deadline_schedule(&queue, 1, record, NULL));
        lh_test_require(test, cnor_deadline_cancel(&queue, record, &first));
        lh_test_require(test, cnor_deadline_schedule(&queue, 1, record, &first));
    }
    else if (!strcmp(selected, "overflow"))
    {
        lh_test_require(test, cnor_deadline_init(&queue, slots, 2, UINT64_MAX - 1u));
        lh_test_require(test, !cnor_deadline_schedule(&queue, 2, record, &first));
        lh_test_require(test, !cnor_deadline_advance(&queue, 2));
        lh_test_require(test, cnor_deadline_schedule(&queue, 1, record, &first));
        lh_test_require(test, cnor_deadline_advance(&queue, 1) && state.now == UINT64_MAX);
        lh_test_require(test, !cnor_deadline_advance(&queue, 1));
    }
    else if (!strcmp(selected, "reentrant"))
    {
        lh_test_require(test, cnor_deadline_schedule(&queue, 1, record, &first));
        lh_test_require(test,
                        cnor_deadline_advance(&queue, 1) && state.rejected && !queue.dispatching);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_deadline_init(&queue, slots, 0, 0));
        lh_test_require(test, !cnor_deadline_schedule(&queue, 0, record, &first));
        lh_test_require(test, !cnor_deadline_schedule(&queue, 1, NULL, NULL));
        lh_test_require(test, !cnor_deadline_advance(&queue, 0));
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
    lh_test_entry_initializer("deadline", "exact", run_case),
    lh_test_entry_initializer("deadline", "order", run_case),
    lh_test_entry_initializer("deadline", "tie", run_case),
    lh_test_entry_initializer("deadline", "cancel", run_case),
    lh_test_entry_initializer("deadline", "capacity", run_case),
    lh_test_entry_initializer("deadline", "overflow", run_case),
    lh_test_entry_initializer("deadline", "reentrant", run_case),
    lh_test_entry_initializer("deadline", "invalid", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
