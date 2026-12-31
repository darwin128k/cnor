/**
 * @file
 * @brief Hosted scalar syscall validation and dispatch tests.
 */
#include "cnor/syscall.h"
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
 * @brief Mock kernel caller state.
 */
struct cnor_test_syscall
{
    /**
     * @brief Current dispatcher, for nested-call validation.
     */
    cnor_syscall_t *dispatcher;
    /**
     * @brief Count of calls to the trusted handler.
     */
    unsigned calls;
    /**
     * @brief Whether to request a nested dispatch.
     */
    lh_bool_t nested;
    /**
     * @brief Outcome observed during nested dispatch.
     */
    cnor_syscall_status_t nested_status;
    /**
     * @brief Whether to inject an invalid result.
     */
    lh_bool_t invalid;
};
/**
 * @brief Alias for trusted mock caller state.
 */
typedef struct cnor_test_syscall cnor_test_syscall_t;

/**
 * @brief Return the sum of two scalars, optionally attempting a nested dispatch.
 * @param[in,out] context Trusted mock caller.
 * @param[in] request Normalized scalar arguments.
 * @return Test operation result.
 */
static cnor_syscall_result_t
handler(void *context, const cnor_syscall_request_t *request)
{
    cnor_test_syscall_t *state = context;
    ++state->calls;
    if (state->nested)
    {
        state->nested_status = cnor_syscall_dispatch(state->dispatcher, state, request).status;
    }
    cnor_syscall_result_t result = {state->invalid ? (cnor_syscall_action_t)99
                                                   : CNOR_SYSCALL_RETURN,
                                    CNOR_SYSCALL_OK, request->first + request->second};
    return result;
}

/**
 * @brief Execute the selected dispatcher test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure or two for unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_syscall_t calls;
    cnor_test_syscall_t state = {&calls, 0, false, CNOR_SYSCALL_OK, false};
    cnor_syscall_entry_t entries[] = {{1, handler}, {2, handler}};
    cnor_syscall_request_t request = {1, 10, 20};
    CHECK(argc == 2);
    CHECK(cnor_syscall_init(&calls, entries, 2));
    if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_syscall_init(NULL, entries, 2));
        CHECK(!cnor_syscall_init(&calls, NULL, 2));
        entries[1].number = 1;
        CHECK(!cnor_syscall_init(&calls, entries, 2));
        entries[1].number = 2;
        entries[1].handler = NULL;
        CHECK(!cnor_syscall_init(&calls, entries, 2));
        CHECK(cnor_syscall_init(&calls, NULL, 0));
        CHECK(cnor_syscall_dispatch(NULL, &state, &request).status == CNOR_SYSCALL_DENIED);
        CHECK(cnor_syscall_dispatch(&calls, &state, NULL).status == CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(argv[1], "dispatch"))
    {
        cnor_syscall_result_t result = cnor_syscall_dispatch(&calls, &state, &request);
        CHECK(result.status == CNOR_SYSCALL_OK && result.value == 30 &&
              result.action == CNOR_SYSCALL_RETURN && state.calls == 1);
    }
    else if (!strcmp(argv[1], "unknown"))
    {
        request.number = 999;
        CHECK(cnor_syscall_dispatch(&calls, &state, &request).status == CNOR_SYSCALL_UNSUPPORTED);
        CHECK(!state.calls);
    }
    else if (!strcmp(argv[1], "nested"))
    {
        state.nested = true;
        CHECK(cnor_syscall_dispatch(&calls, &state, &request).status == CNOR_SYSCALL_OK);
        CHECK(state.nested_status == CNOR_SYSCALL_DENIED && state.calls == 1 && !calls.dispatching);
    }
    else if (!strcmp(argv[1], "bad_result"))
    {
        state.invalid = true;
        CHECK(cnor_syscall_dispatch(&calls, &state, &request).status == CNOR_SYSCALL_DENIED);
        CHECK(state.calls == 1 && !calls.dispatching);
    }
    else
    {
        return 2;
    }
    return 0;
}
