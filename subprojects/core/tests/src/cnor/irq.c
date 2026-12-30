/**
 * @file
 * @brief Hosted interrupt dispatcher tests.
 */
#include "cnor/irq.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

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
 * @brief Controller or listener event log.
 */
struct cnor_test_irq_state
{
    /**
     * @brief Number of delivered registered events.
     */
    unsigned handled;
    /**
     * @brief Number of controller completions.
     */
    unsigned completed;
    /**
     * @brief Handler count observed by the completion callback.
     */
    unsigned handled_at_completion;
    /**
     * @brief Last delivered source.
     */
    uint32_t source;
};

/**
 * @brief Alias for the named test state.
 */
typedef struct cnor_test_irq_state cnor_test_irq_state_t;

/**
 * @brief Record one handler invocation.
 * @param[in,out] context Test state.
 * @param[in] source Delivered source.
 */
static void
handler(void *context, uint32_t source)
{
    cnor_test_irq_state_t *state = context;
    ++state->handled;
    state->source = source;
}

/**
 * @brief Record controller completion and observe handler order.
 * @param[in,out] context Test state.
 * @param[in] source Completed source.
 */
static void
complete(void *context, uint32_t source)
{
    cnor_test_irq_state_t *state = context;
    ++state->completed;
    state->handled_at_completion = state->handled;
    state->source = source;
}

/**
 * @brief Run a selected interrupt test.
 * @param[in] argc Argument count.
 * @param[in] argv Test name argument.
 * @return Zero for success, nonzero for failed or unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_test_irq_state_t state = {0, 0, 0, 0};
    cnor_irq_slot_t slots[3];
    cnor_irq_dispatcher_t dispatcher;
    CHECK(argc == 2);
    CHECK(cnor_irq_init(&dispatcher, slots, 3, complete, &state));
    if (!strcmp(argv[1], "order"))
    {
        CHECK(cnor_irq_bind(&dispatcher, 2, handler, &state));
        CHECK(cnor_irq_dispatch(&dispatcher, 2));
        CHECK(state.handled == 1 && state.completed == 1 && state.handled_at_completion == 1);
        CHECK(state.source == 2);
    }
    else if (!strcmp(argv[1], "unbound"))
    {
        CHECK(!cnor_irq_dispatch(&dispatcher, 1));
        CHECK(!state.handled && state.completed == 1 && state.source == 1);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_irq_init(NULL, slots, 3, complete, &state));
        CHECK(!cnor_irq_init(&dispatcher, slots, 3, NULL, &state));
        CHECK(!cnor_irq_bind(&dispatcher, 3, handler, &state));
        CHECK(!cnor_irq_bind(&dispatcher, 0, NULL, &state));
        CHECK(!cnor_irq_dispatch(&dispatcher, 3));
        CHECK(!state.handled && !state.completed);
    }
    else if (!strcmp(argv[1], "duplicate"))
    {
        CHECK(cnor_irq_bind(&dispatcher, 1, handler, &state));
        CHECK(!cnor_irq_bind(&dispatcher, 1, handler, &state));
        CHECK(cnor_irq_dispatch(&dispatcher, 1));
        CHECK(state.handled == 1 && state.completed == 1);
    }
    else if (!strcmp(argv[1], "independent"))
    {
        cnor_test_irq_state_t timer = {0, 0, 0, 0}, device = {0, 0, 0, 0};
        CHECK(cnor_irq_bind(&dispatcher, 0, handler, &timer));
        CHECK(cnor_irq_bind(&dispatcher, 2, handler, &device));
        CHECK(cnor_irq_dispatch(&dispatcher, 0));
        CHECK(cnor_irq_dispatch(&dispatcher, 2));
        CHECK(timer.handled == 1 && timer.source == 0);
        CHECK(device.handled == 1 && device.source == 2 && state.completed == 2);
        CHECK(cnor_irq_unbind(&dispatcher, 2));
        CHECK(!cnor_irq_dispatch(&dispatcher, 2));
        CHECK(cnor_irq_dispatch(&dispatcher, 0));
        CHECK(timer.handled == 2 && device.handled == 1 && state.completed == 4);
    }
    else if (!strcmp(argv[1], "unbind"))
    {
        CHECK(cnor_irq_bind(&dispatcher, 1, handler, &state));
        CHECK(cnor_irq_unbind(&dispatcher, 1));
        CHECK(!cnor_irq_unbind(&dispatcher, 1));
        CHECK(!cnor_irq_dispatch(&dispatcher, 1));
        CHECK(!state.handled && state.completed == 1);
        CHECK(cnor_irq_bind(&dispatcher, 1, handler, &state));
    }
    else
    {
        return 2;
    }
    return 0;
}
