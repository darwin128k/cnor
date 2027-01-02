/**
 * @file
 * @brief Hosted interrupt dispatcher tests.
 */
#include "cnor/irq.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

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
    lh_u32_t source;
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
handler(void *context, lh_u32_t source)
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
complete(void *context, lh_u32_t source)
{
    cnor_test_irq_state_t *state = context;
    ++state->completed;
    state->handled_at_completion = state->handled;
    state->source = source;
}

/**
 * @brief Run a selected interrupt test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_irq_state_t state = {0, 0, 0, 0};
    cnor_irq_slot_t slots[3];
    cnor_irq_dispatcher_t dispatcher;
    lh_test_require(test, cnor_irq_init(&dispatcher, slots, 3, complete, &state));
    if (!strcmp(selected, "order"))
    {
        lh_test_require(test, cnor_irq_bind(&dispatcher, 2, handler, &state));
        lh_test_require(test, cnor_irq_dispatch(&dispatcher, 2));
        lh_test_require(test, state.handled == 1 && state.completed == 1 &&
                                  state.handled_at_completion == 1);
        lh_test_require(test, state.source == 2);
    }
    else if (!strcmp(selected, "unbound"))
    {
        lh_test_require(test, !cnor_irq_dispatch(&dispatcher, 1));
        lh_test_require(test, !state.handled && state.completed == 1 && state.source == 1);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_irq_init(NULL, slots, 3, complete, &state));
        lh_test_require(test, !cnor_irq_init(&dispatcher, slots, 3, NULL, &state));
        lh_test_require(test, !cnor_irq_bind(&dispatcher, 3, handler, &state));
        lh_test_require(test, !cnor_irq_bind(&dispatcher, 0, NULL, &state));
        lh_test_require(test, !cnor_irq_dispatch(&dispatcher, 3));
        lh_test_require(test, !state.handled && !state.completed);
    }
    else if (!strcmp(selected, "duplicate"))
    {
        lh_test_require(test, cnor_irq_bind(&dispatcher, 1, handler, &state));
        lh_test_require(test, !cnor_irq_bind(&dispatcher, 1, handler, &state));
        lh_test_require(test, cnor_irq_dispatch(&dispatcher, 1));
        lh_test_require(test, state.handled == 1 && state.completed == 1);
    }
    else if (!strcmp(selected, "independent"))
    {
        cnor_test_irq_state_t timer = {0, 0, 0, 0}, device = {0, 0, 0, 0};
        lh_test_require(test, cnor_irq_bind(&dispatcher, 0, handler, &timer));
        lh_test_require(test, cnor_irq_bind(&dispatcher, 2, handler, &device));
        lh_test_require(test, cnor_irq_dispatch(&dispatcher, 0));
        lh_test_require(test, cnor_irq_dispatch(&dispatcher, 2));
        lh_test_require(test, timer.handled == 1 && timer.source == 0);
        lh_test_require(test, device.handled == 1 && device.source == 2 && state.completed == 2);
        lh_test_require(test, cnor_irq_unbind(&dispatcher, 2));
        lh_test_require(test, !cnor_irq_dispatch(&dispatcher, 2));
        lh_test_require(test, cnor_irq_dispatch(&dispatcher, 0));
        lh_test_require(test, timer.handled == 2 && device.handled == 1 && state.completed == 4);
    }
    else if (!strcmp(selected, "unbind"))
    {
        lh_test_require(test, cnor_irq_bind(&dispatcher, 1, handler, &state));
        lh_test_require(test, !cnor_irq_unbind_exact(&dispatcher, 1, handler, NULL));
        lh_test_require(test, !cnor_irq_unbind_exact(&dispatcher, 1, complete, &state));
        lh_test_require(test, cnor_irq_unbind_exact(&dispatcher, 1, handler, &state));
        lh_test_require(test, !cnor_irq_unbind(&dispatcher, 1));
        lh_test_require(test, !cnor_irq_dispatch(&dispatcher, 1));
        lh_test_require(test, !state.handled && state.completed == 1);
        lh_test_require(test, cnor_irq_bind(&dispatcher, 1, handler, &state));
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
    lh_test_entry_initializer("irq", "order", run_case),
    lh_test_entry_initializer("irq", "unbound", run_case),
    lh_test_entry_initializer("irq", "invalid", run_case),
    lh_test_entry_initializer("irq", "duplicate", run_case),
    lh_test_entry_initializer("irq", "unbind", run_case),
    lh_test_entry_initializer("irq", "independent", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
