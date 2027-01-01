/**
 * @file
 * @brief Hosted synchronous exception policy tests.
 */
#include "cnor/exception.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Observations and injected policy outcome.
 */
struct cnor_test_exception
{
    /**
     * @brief Borrowed dispatcher, used for the nested-call test.
     */
    cnor_exception_dispatcher_t *dispatcher;
    /**
     * @brief Configured policy result.
     */
    cnor_exception_action_t action;
    /**
     * @brief Count of policy calls.
     */
    unsigned calls;
    /**
     * @brief Whether to attempt a nested dispatch.
     */
    lh_bool_t nested;
    /**
     * @brief Result of the nested attempt.
     */
    cnor_exception_action_t nested_result;
    /**
     * @brief Copied normalized event.
     */
    cnor_exception_event_t seen;
};
/**
 * @brief Alias for observed test policy state.
 */
typedef struct cnor_test_exception cnor_test_exception_t;

/**
 * @brief Record the event and return the configured action.
 * @param[in,out] context Mock policy state.
 * @param[in] event Borrowed event.
 * @return Configured action.
 */
static cnor_exception_action_t
handler(void *context, const cnor_exception_event_t *event)
{
    cnor_test_exception_t *state = context;
    state->seen = *event;
    ++state->calls;
    if (state->nested)
    {
        state->nested_result = cnor_exception_dispatch(state->dispatcher, event);
    }
    return state->action;
}

/**
 * @brief Run the selected exception policy test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_exception_dispatcher_t dispatcher;
    cnor_test_exception_t state = {0};
    state.dispatcher = &dispatcher;
    state.action = CNOR_EXCEPTION_RESUME;
    cnor_exception_event_t event = {CNOR_EXCEPTION_PAGE_FAULT,
                                    CNOR_EXCEPTION_NOT_PRESENT,
                                    CNOR_EXCEPTION_ACCESS_READ,
                                    0x1000,
                                    0x4000,
                                    false};
    lh_test_require(test, cnor_exception_init(&dispatcher, handler, &state));
    if (!strcmp(selected, "resume"))
    {
        lh_test_require(test,
                        cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        lh_test_require(test, state.calls == 1 && state.seen.address == 0x4000 &&
                                  state.seen.instruction == 0x1000);
        lh_test_require(test, !dispatcher.dispatching);
    }
    else if (!strcmp(selected, "unknown_access"))
    {
        event.access = CNOR_EXCEPTION_ACCESS_UNKNOWN;
        lh_test_require(test,
                        cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        lh_test_require(test,
                        state.calls == 1 && state.seen.access == CNOR_EXCEPTION_ACCESS_UNKNOWN);
        event.access = (cnor_exception_access_t)99;
        lh_test_require(test, cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        lh_test_require(test, state.calls == 1);
    }
    else if (!strcmp(selected, "stop"))
    {
        state.action = CNOR_EXCEPTION_STOP;
        lh_test_require(test, cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        lh_test_require(test, state.calls == 1);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_exception_init(NULL, handler, &state));
        lh_test_require(test, !cnor_exception_init(&dispatcher, NULL, &state));
        lh_test_require(test, cnor_exception_dispatch(NULL, &event) == CNOR_EXCEPTION_STOP);
        lh_test_require(test, cnor_exception_dispatch(&dispatcher, NULL) == CNOR_EXCEPTION_STOP);
        event.access = CNOR_EXCEPTION_ACCESS_NONE;
        lh_test_require(test, cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        lh_test_require(test, !state.calls);
    }
    else if (!strcmp(selected, "nested"))
    {
        state.nested = true;
        state.nested_result = CNOR_EXCEPTION_RESUME;
        lh_test_require(test,
                        cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        lh_test_require(test, state.calls == 1 && state.nested_result == CNOR_EXCEPTION_STOP);
        lh_test_require(test, !dispatcher.dispatching);
    }
    else if (!strcmp(selected, "invalid_action"))
    {
        state.action = (cnor_exception_action_t)99;
        lh_test_require(test, cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        lh_test_require(test, state.calls == 1);
    }
    else if (!strcmp(selected, "recovery"))
    {
        event.reason = CNOR_EXCEPTION_PROTECTION;
        event.access = CNOR_EXCEPTION_ACCESS_WRITE;
        lh_test_require(test, cnor_exception_arm_recovery(&dispatcher, 0x4000, 0x1000, 0x1010));
        lh_test_require(test, !cnor_exception_arm_recovery(&dispatcher, 0x4000, 0x1000, 0x1020));
        event.address = 0x4004;
        lh_test_require(test, !cnor_exception_resume_address(&dispatcher, &event) && !state.calls);
        event.address = 0x4000;
        event.user_mode = true;
        lh_test_require(test, !cnor_exception_resume_address(&dispatcher, &event) && !state.calls);
        event.user_mode = false;
        event.access = CNOR_EXCEPTION_ACCESS_READ;
        lh_test_require(test, !cnor_exception_resume_address(&dispatcher, &event) && !state.calls);
        event.access = CNOR_EXCEPTION_ACCESS_WRITE;
        lh_test_require(test, cnor_exception_resume_address(&dispatcher, &event) == 0x1010);
        lh_test_require(test, !dispatcher.recovery.armed && state.calls == 1);
        lh_test_require(test, cnor_exception_resume_address(&dispatcher, &event) == 0x1000);
        lh_test_require(test, cnor_exception_arm_recovery(&dispatcher, 0x4000, 0x1000, 0x1010));
        state.action = CNOR_EXCEPTION_STOP;
        lh_test_require(test, !cnor_exception_resume_address(&dispatcher, &event) &&
                                  !dispatcher.recovery.armed);
    }
    else if (!strcmp(selected, "breakpoint"))
    {
        event.kind = CNOR_EXCEPTION_BREAKPOINT;
        lh_test_require(test, cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        event.reason = CNOR_EXCEPTION_REASON_NONE;
        event.access = CNOR_EXCEPTION_ACCESS_NONE;
        event.address = 0;
        lh_test_require(test,
                        cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        lh_test_require(test, state.calls == 1 && state.seen.kind == CNOR_EXCEPTION_BREAKPOINT);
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
    lh_test_entry_initializer("exception", "resume", run_case),
    lh_test_entry_initializer("exception", "stop", run_case),
    lh_test_entry_initializer("exception", "invalid", run_case),
    lh_test_entry_initializer("exception", "nested", run_case),
    lh_test_entry_initializer("exception", "invalid_action", run_case),
    lh_test_entry_initializer("exception", "breakpoint", run_case),
    lh_test_entry_initializer("exception", "unknown_access", run_case),
    lh_test_entry_initializer("exception", "recovery", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
