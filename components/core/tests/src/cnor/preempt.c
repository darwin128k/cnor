/**
 * @file
 * @brief Hosted verification of shared preemption policy and mask transitions.
 */
#include "cnor/task/preempt.h"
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
 * @brief Fake normal IRQ enable flag for a single hosted CPU.
 */
static lh_bool_t enabled;

/**
 * @brief Fake IRQ enable.
 */
static void
enable(void)
{
    enabled = true;
}

/**
 * @brief Fake IRQ disable.
 */
static void
disable(void)
{
    enabled = false;
}

/**
 * @brief Fake current IRQ delivery state.
 * @return true when enabled.
 */
static lh_bool_t
is_enabled(void)
{
    return enabled;
}

/**
 * @brief Fake terminal context, not a simulator of suspended stacks.
 */
struct cnor_test_preempt_context
{
    /**
     * @brief Initial continuation if prepared.
     */
    cnor_stack_bootstrap_fn_t bootstrap;
    /**
     * @brief Borrowed continuation argument.
     */
    void *argument;
};
/**
 * @brief Alias for the fake context.
 */
typedef struct cnor_test_preempt_context cnor_test_preempt_context_t;

/**
 * @brief Store a bootstrap callback for a terminal hosted execution.
 * @param[out] context Fake context.
 * @param[in,out] stack Unused stack.
 * @param[in] size Unused stack extent.
 * @param[in] bootstrap Initial continuation.
 * @param[in,out] argument Borrowed continuation argument.
 * @return true.
 */
static lh_bool_t
prepare(void *context, void *stack, size_t size, cnor_stack_bootstrap_fn_t bootstrap,
        void *argument)
{
    (void)stack;
    (void)size;
    cnor_test_preempt_context_t *native = context;
    native->bootstrap = bootstrap;
    native->argument = argument;
    return true;
}

/**
 * @brief Model first entry and terminal return without actual stack switching.
 * @param[out] from Unused saved context.
 * @param[in] to Target fake context.
 */
static void
switch_context(void *from, const void *to)
{
    (void)from;
    const cnor_test_preempt_context_t *native = to;
    if (native->bootstrap)
    {
        native->bootstrap(native->argument);
    }
}

/**
 * @brief Verify interrupts are enabled only inside task code.
 * @param[in,out] context Borrowed flag set when the entry executes.
 * @param[in] control Portable task controls.
 * @return true when the execution boundary is correct.
 */
static lh_bool_t
entry(void *context, const cnor_task_control_t *control)
{
    *(lh_bool_t *)context = true;
    return enabled && control->yield && !control->wait && !control->signal;
}

/**
 * @brief Execute the selected preemption policy test.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the selected test.
 * @return Zero for success, nonzero otherwise.
 */
int
main(int argc, char **argv)
{
    cnor_irq_mask_backend_t mask = {enable, disable, is_enabled};
    cnor_stack_backend_t backend = {prepare, switch_context};
    cnor_preempt_session_t session;
    cnor_preempt_task_t task;
    cnor_test_preempt_context_t native = {0};
    cnor_test_preempt_context_t host = {0};
    uint8_t stack[32];
    lh_bool_t ran = false;
    CHECK(argc == 2);
    CHECK(cnor_preempt_init(&session, &mask, 2));
    CHECK(cnor_preempt_task_init(&task, &session, &backend, &native, &host, stack, sizeof(stack),
                                 entry, &ran));
    if (!strcmp(argv[1], "complete"))
    {
        CHECK(cnor_preempt_resume(&task) == CNOR_TASK_FINISHED);
        CHECK(ran && !enabled && !session.current && task.started);
        CHECK(cnor_preempt_resume(&task) == CNOR_TASK_ERROR);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_preempt_init(&session, NULL, 2));
        CHECK(!cnor_preempt_init(&session, &mask, 0));
        CHECK(cnor_preempt_resume(NULL) == CNOR_TASK_ERROR);
        enable();
        CHECK(cnor_preempt_resume(&task) == CNOR_TASK_ERROR && !ran);
    }
    else if (!strcmp(argv[1], "idle"))
    {
        cnor_preempt_tick(&session);
        CHECK(session.quantum.remaining == 2 && !session.failed && !task.preemptions);
    }
    else if (!strcmp(argv[1], "mask_violation"))
    {
        session.current = &task;
        enable();
        cnor_preempt_tick(&session);
        CHECK(session.failed && !task.preemptions && session.quantum.remaining == 2);
    }
    else
    {
        return 2;
    }
    return 0;
}
