/**
 * @file
 * @brief Hosted synchronous exception policy tests.
 */
#include "cnor/exception.h"
#include <stdio.h>
#include <string.h>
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
 * @param[in] argc Argument count.
 * @param[in] argv Test-name argument.
 * @return Zero for success, nonzero for failure or unknown case.
 */
int
main(int argc, char **argv)
{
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
    CHECK(argc == 2);
    CHECK(cnor_exception_init(&dispatcher, handler, &state));
    if (!strcmp(argv[1], "resume"))
    {
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        CHECK(state.calls == 1 && state.seen.address == 0x4000 && state.seen.instruction == 0x1000);
        CHECK(!dispatcher.dispatching);
    }
    else if (!strcmp(argv[1], "unknown_access"))
    {
        event.access = CNOR_EXCEPTION_ACCESS_UNKNOWN;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        CHECK(state.calls == 1 && state.seen.access == CNOR_EXCEPTION_ACCESS_UNKNOWN);
        event.access = (cnor_exception_access_t)99;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        CHECK(state.calls == 1);
    }
    else if (!strcmp(argv[1], "stop"))
    {
        state.action = CNOR_EXCEPTION_STOP;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        CHECK(state.calls == 1);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_exception_init(NULL, handler, &state));
        CHECK(!cnor_exception_init(&dispatcher, NULL, &state));
        CHECK(cnor_exception_dispatch(NULL, &event) == CNOR_EXCEPTION_STOP);
        CHECK(cnor_exception_dispatch(&dispatcher, NULL) == CNOR_EXCEPTION_STOP);
        event.access = CNOR_EXCEPTION_ACCESS_NONE;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        CHECK(!state.calls);
    }
    else if (!strcmp(argv[1], "nested"))
    {
        state.nested = true;
        state.nested_result = CNOR_EXCEPTION_RESUME;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        CHECK(state.calls == 1 && state.nested_result == CNOR_EXCEPTION_STOP);
        CHECK(!dispatcher.dispatching);
    }
    else if (!strcmp(argv[1], "invalid_action"))
    {
        state.action = (cnor_exception_action_t)99;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        CHECK(state.calls == 1);
    }
    else if (!strcmp(argv[1], "recovery"))
    {
        event.reason = CNOR_EXCEPTION_PROTECTION;
        event.access = CNOR_EXCEPTION_ACCESS_WRITE;
        CHECK(cnor_exception_arm_recovery(&dispatcher, 0x4000, 0x1000, 0x1010));
        CHECK(!cnor_exception_arm_recovery(&dispatcher, 0x4000, 0x1000, 0x1020));
        event.address = 0x4004;
        CHECK(!cnor_exception_resume_address(&dispatcher, &event) && !state.calls);
        event.address = 0x4000;
        event.user_mode = true;
        CHECK(!cnor_exception_resume_address(&dispatcher, &event) && !state.calls);
        event.user_mode = false;
        event.access = CNOR_EXCEPTION_ACCESS_READ;
        CHECK(!cnor_exception_resume_address(&dispatcher, &event) && !state.calls);
        event.access = CNOR_EXCEPTION_ACCESS_WRITE;
        CHECK(cnor_exception_resume_address(&dispatcher, &event) == 0x1010);
        CHECK(!dispatcher.recovery.armed && state.calls == 1);
        CHECK(cnor_exception_resume_address(&dispatcher, &event) == 0x1000);
        CHECK(cnor_exception_arm_recovery(&dispatcher, 0x4000, 0x1000, 0x1010));
        state.action = CNOR_EXCEPTION_STOP;
        CHECK(!cnor_exception_resume_address(&dispatcher, &event) && !dispatcher.recovery.armed);
    }
    else if (!strcmp(argv[1], "breakpoint"))
    {
        event.kind = CNOR_EXCEPTION_BREAKPOINT;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_STOP);
        event.reason = CNOR_EXCEPTION_REASON_NONE;
        event.access = CNOR_EXCEPTION_ACCESS_NONE;
        event.address = 0;
        CHECK(cnor_exception_dispatch(&dispatcher, &event) == CNOR_EXCEPTION_RESUME);
        CHECK(state.calls == 1 && state.seen.kind == CNOR_EXCEPTION_BREAKPOINT);
    }
    else
    {
        return 2;
    }
    return 0;
}
