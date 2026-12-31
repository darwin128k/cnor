/**
 * @file
 * @brief Hosted timer lifecycle and notification tests.
 */
#include "cnor/timer.h"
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
 * @brief Observable timer backend state.
 */
struct cnor_test_timer_state
{
    /**
     * @brief Number of backend programming calls.
     */
    unsigned programs;
    /**
     * @brief Number of backend stop calls.
     */
    unsigned stops;
    /**
     * @brief Number of listener notifications.
     */
    unsigned ticks;
    /**
     * @brief Most recent requested frequency.
     */
    uint32_t frequency;
    /**
     * @brief Injected backend programming failure.
     */
    lh_bool_t fail;
};

/**
 * @brief Alias for the named test state.
 */
typedef struct cnor_test_timer_state cnor_test_timer_state_t;

/**
 * @brief Record the requested backend configuration.
 * @param[in,out] context Test backend state.
 * @param[in] frequency_hz Requested frequency.
 * @return true unless a failure is injected.
 */
static lh_bool_t
program(void *context, uint32_t frequency_hz)
{
    cnor_test_timer_state_t *state = context;
    ++state->programs;
    state->frequency = frequency_hz;
    return !state->fail;
}

/**
 * @brief Record a hardware stop operation.
 * @param[in,out] context Test backend state.
 */
static void
stop(void *context)
{
    cnor_test_timer_state_t *state = context;
    ++state->stops;
}

/**
 * @brief Count one delivered listener notification.
 * @param[in,out] context Test listener state.
 */
static void
listener(void *context)
{
    cnor_test_timer_state_t *state = context;
    ++state->ticks;
}

/**
 * @brief Run a selected timer test.
 * @param[in] argc Argument count.
 * @param[in] argv Test name argument.
 * @return Zero for success, nonzero for failed or unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_test_timer_state_t state = {0, 0, 0, 0, false};
    cnor_timer_backend_t backend = {program, stop, &state};
    cnor_timer_t timer;
    CHECK(argc == 2);
    CHECK(cnor_timer_init(&timer, &backend));
    if (!strcmp(argv[1], "events"))
    {
        CHECK(cnor_timer_start(&timer, 100, listener, &state));
        CHECK(state.programs == 1 && state.frequency == 100);
        CHECK(cnor_timer_notify(&timer) && cnor_timer_notify(&timer));
        CHECK(state.ticks == 2);
        cnor_timer_stop(&timer);
        CHECK(state.stops == 1 && !cnor_timer_notify(&timer));
    }
    else if (!strcmp(argv[1], "inactive"))
    {
        CHECK(!cnor_timer_notify(&timer));
        cnor_timer_stop(&timer);
        CHECK(!state.ticks && !state.stops);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_timer_init(NULL, &backend));
        CHECK(!cnor_timer_init(&timer, NULL));
        CHECK(!cnor_timer_start(&timer, 0, listener, &state));
        CHECK(!cnor_timer_start(&timer, 100, NULL, &state));
        CHECK(!state.programs);
    }
    else if (!strcmp(argv[1], "busy"))
    {
        CHECK(cnor_timer_start(&timer, 100, listener, &state));
        CHECK(!cnor_timer_start(&timer, 200, listener, &state));
        CHECK(state.programs == 1 && state.frequency == 100);
        cnor_timer_stop(&timer);
        cnor_timer_stop(&timer);
        CHECK(state.stops == 1);
        CHECK(cnor_timer_start(&timer, 200, listener, &state));
        CHECK(state.programs == 2 && state.frequency == 200);
        cnor_timer_stop(&timer);
    }
    else if (!strcmp(argv[1], "failure"))
    {
        state.fail = true;
        CHECK(!cnor_timer_start(&timer, 100, listener, &state));
        CHECK(state.programs == 1 && !cnor_timer_notify(&timer));
        cnor_timer_stop(&timer);
        CHECK(!state.stops && !state.ticks);
    }
    else
    {
        return 2;
    }
    return 0;
}
