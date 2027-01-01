/**
 * @file
 * @brief Hosted scalar syscall validation and dispatch tests.
 */
#include "cnor/syscall.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_syscall_t calls;
    cnor_test_syscall_t state = {&calls, 0, false, CNOR_SYSCALL_OK, false};
    cnor_syscall_entry_t entries[] = {{1, handler}, {2, handler}};
    cnor_syscall_request_t request = {1, 10, 20};
    lh_test_require(test, cnor_syscall_init(&calls, entries, 2));
    if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_syscall_init(NULL, entries, 2));
        lh_test_require(test, !cnor_syscall_init(&calls, NULL, 2));
        entries[1].number = 1;
        lh_test_require(test, !cnor_syscall_init(&calls, entries, 2));
        entries[1].number = 2;
        entries[1].handler = NULL;
        lh_test_require(test, !cnor_syscall_init(&calls, entries, 2));
        lh_test_require(test, cnor_syscall_init(&calls, NULL, 0));
        lh_test_require(test, cnor_syscall_dispatch(NULL, &state, &request).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        cnor_syscall_dispatch(&calls, &state, NULL).status == CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "dispatch"))
    {
        cnor_syscall_result_t result = cnor_syscall_dispatch(&calls, &state, &request);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && result.value == 30 &&
                                  result.action == CNOR_SYSCALL_RETURN && state.calls == 1);
    }
    else if (!strcmp(selected, "unknown"))
    {
        request.number = 999;
        lh_test_require(test, cnor_syscall_dispatch(&calls, &state, &request).status ==
                                  CNOR_SYSCALL_UNSUPPORTED);
        lh_test_require(test, !state.calls);
    }
    else if (!strcmp(selected, "nested"))
    {
        state.nested = true;
        lh_test_require(test,
                        cnor_syscall_dispatch(&calls, &state, &request).status == CNOR_SYSCALL_OK);
        lh_test_require(test, state.nested_status == CNOR_SYSCALL_DENIED && state.calls == 1 &&
                                  !calls.dispatching);
    }
    else if (!strcmp(selected, "bad_result"))
    {
        state.invalid = true;
        lh_test_require(test, cnor_syscall_dispatch(&calls, &state, &request).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, state.calls == 1 && !calls.dispatching);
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
    lh_test_entry_initializer("syscall", "invalid", run_case),
    lh_test_entry_initializer("syscall", "dispatch", run_case),
    lh_test_entry_initializer("syscall", "unknown", run_case),
    lh_test_entry_initializer("syscall", "nested", run_case),
    lh_test_entry_initializer("syscall", "bad_result", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
