/**
 * @file
 * @brief Hosted execution-lifecycle tests with a non-switching terminal fake backend.
 */
#include "cnor/task/stack.h"
#include <stdint.h>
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
 * @brief Fake native context for preparation and terminal lifecycle tests.
 *
 * It does not simulate stack suspension; real QEMU targets test that behavior.
 */
struct cnor_test_stack_context
{
    /**
     * @brief Bootstrap callback stored by the fake preparation.
     */
    cnor_stack_bootstrap_fn_t bootstrap;
    /**
     * @brief Borrowed bootstrap argument.
     */
    void *argument;
    /**
     * @brief Whether preparation should reject storage.
     */
    lh_bool_t reject;
};
/**
 * @brief Alias for the fake native context.
 */
typedef struct cnor_test_stack_context cnor_test_stack_context_t;

/**
 * @brief Store a bootstrap callback without creating a real stack.
 * @param[out] context Fake context.
 * @param[in,out] stack Unused stack storage.
 * @param[in] size Provided stack extent.
 * @param[in] bootstrap Initial continuation.
 * @param[in,out] argument Borrowed continuation argument.
 * @return true unless a failure is injected.
 */
static lh_bool_t
prepare(void *context, void *stack, size_t size, cnor_stack_bootstrap_fn_t bootstrap,
        void *argument)
{
    (void)stack;
    (void)size;
    cnor_test_stack_context_t *native = context;
    if (native->reject)
    {
        return false;
    }
    native->bootstrap = bootstrap;
    native->argument = argument;
    return true;
}

/**
 * @brief Model only a first entry and terminal return, not suspended continuations.
 * @param[out] from Unused saved context.
 * @param[in] to Target fake context.
 */
static void
switch_context(void *from, const void *to)
{
    (void)from;
    const cnor_test_stack_context_t *native = to;
    if (native->bootstrap)
    {
        native->bootstrap(native->argument);
    }
}

/**
 * @brief Complete or fail with a caller-provided outcome.
 * @param[in,out] context Borrowed success flag.
 * @param[in] control Portable task controls.
 * @return Requested outcome if the initial controls are valid.
 */
static lh_bool_t
entry(void *context, const cnor_task_control_t *control)
{
    return *(lh_bool_t *)context && control->yield && !control->wait && !control->signal;
}

/**
 * @brief Execute the selected shared-stack lifecycle test.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the selected test.
 * @return Zero for success, nonzero otherwise.
 */
int
main(int argc, char **argv)
{
    cnor_stack_task_t task;
    cnor_test_stack_context_t native = {0};
    cnor_test_stack_context_t host = {0};
    cnor_stack_backend_t backend = {prepare, switch_context};
    uint8_t stack[32];
    lh_bool_t success = true;
    CHECK(argc == 2);
    CHECK(cnor_stack_task_init(&task, &backend, &native, &host, stack, sizeof(stack), entry,
                               &success));
    if (!strcmp(argv[1], "complete"))
    {
        CHECK(cnor_stack_task_resume(&task) == CNOR_TASK_FINISHED && !task.active);
        CHECK(cnor_stack_task_resume(&task) == CNOR_TASK_ERROR);
    }
    else if (!strcmp(argv[1], "failure"))
    {
        success = false;
        CHECK(cnor_stack_task_resume(&task) == CNOR_TASK_ERROR && !task.active);
        CHECK(task.result == CNOR_TASK_ERROR);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_stack_task_init(&task, NULL, &native, &host, stack, sizeof(stack), entry,
                                    &success));
        CHECK(!cnor_stack_task_init(&task, &backend, &native, &native, stack, sizeof(stack), entry,
                                    &success));
        CHECK(!cnor_stack_task_init(&task, &backend, &native, &host, stack, 0, entry, &success));
        native.reject = true;
        CHECK(!cnor_stack_task_init(&task, &backend, &native, &host, stack, sizeof(stack), entry,
                                    &success));
    }
    else if (!strcmp(argv[1], "inactive"))
    {
        CHECK(!cnor_stack_task_suspend(&task, CNOR_TASK_YIELDED));
        CHECK(!cnor_stack_task_suspend(&task, CNOR_TASK_BLOCKED));
        CHECK(cnor_stack_task_resume(NULL) == CNOR_TASK_ERROR);
        task.active = true;
        CHECK(cnor_stack_task_resume(&task) == CNOR_TASK_ERROR);
    }
    else
    {
        return 2;
    }
    return 0;
}
