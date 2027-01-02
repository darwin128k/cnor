/**
 * @file
 * @brief Hosted timer lifecycle and notification tests.
 */
#include "cnor/timer.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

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
    lh_u32_t frequency;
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
program(void *context, lh_u32_t frequency_hz)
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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_timer_state_t state = {0, 0, 0, 0, false};
    cnor_timer_backend_t backend = {program, stop, &state};
    cnor_timer_t timer;
    lh_test_require(test, cnor_timer_init(&timer, &backend));
    if (!strcmp(selected, "events"))
    {
        lh_test_require(test, cnor_timer_start(&timer, 100, listener, &state));
        lh_test_require(test, state.programs == 1 && state.frequency == 100);
        lh_test_require(test, cnor_timer_notify(&timer) && cnor_timer_notify(&timer));
        lh_test_require(test, state.ticks == 2);
        cnor_timer_stop(&timer);
        lh_test_require(test, state.stops == 1 && !cnor_timer_notify(&timer));
    }
    else if (!strcmp(selected, "exact_stop"))
    {
        lh_test_require(test, cnor_timer_start(&timer, 100, listener, &state));
        lh_test_require(test, !cnor_timer_stop_exact(&timer, listener, NULL));
        lh_test_require(test, !cnor_timer_stop_exact(&timer, NULL, &state));
        lh_test_require(test, timer.active && !state.stops && cnor_timer_notify(&timer));
        lh_test_require(test, cnor_timer_stop_exact(&timer, listener, &state));
        lh_test_require(test, !cnor_timer_stop_exact(&timer, listener, &state));
        lh_test_require(test, state.stops == 1 && !cnor_timer_notify(&timer));
    }
    else if (!strcmp(selected, "inactive"))
    {
        lh_test_require(test, !cnor_timer_notify(&timer));
        cnor_timer_stop(&timer);
        lh_test_require(test, !state.ticks && !state.stops);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_timer_init(NULL, &backend));
        lh_test_require(test, !cnor_timer_init(&timer, NULL));
        lh_test_require(test, !cnor_timer_start(&timer, 0, listener, &state));
        lh_test_require(test, !cnor_timer_start(&timer, 100, NULL, &state));
        lh_test_require(test, !state.programs);
    }
    else if (!strcmp(selected, "busy"))
    {
        lh_test_require(test, cnor_timer_start(&timer, 100, listener, &state));
        lh_test_require(test, !cnor_timer_start(&timer, 200, listener, &state));
        lh_test_require(test, state.programs == 1 && state.frequency == 100);
        cnor_timer_stop(&timer);
        cnor_timer_stop(&timer);
        lh_test_require(test, state.stops == 1);
        lh_test_require(test, cnor_timer_start(&timer, 200, listener, &state));
        lh_test_require(test, state.programs == 2 && state.frequency == 200);
        cnor_timer_stop(&timer);
    }
    else if (!strcmp(selected, "failure"))
    {
        state.fail = true;
        lh_test_require(test, !cnor_timer_start(&timer, 100, listener, &state));
        lh_test_require(test, state.programs == 1 && !cnor_timer_notify(&timer));
        cnor_timer_stop(&timer);
        lh_test_require(test, !state.stops && !state.ticks);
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
    lh_test_entry_initializer("timer", "events", run_case),
    lh_test_entry_initializer("timer", "exact_stop", run_case),
    lh_test_entry_initializer("timer", "inactive", run_case),
    lh_test_entry_initializer("timer", "invalid", run_case),
    lh_test_entry_initializer("timer", "busy", run_case),
    lh_test_entry_initializer("timer", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
