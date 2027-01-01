/**
 * @file
 * @brief Hosted event token and scheduler wait/wake transition tests.
 */
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Mock task executing a single event wait.
 */
struct cnor_test_wait
{
    /**
     * @brief Scheduler managing the mock task.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Event shared with other tasks.
     */
    cnor_event_t *event;
    /**
     * @brief Number of resume callbacks.
     */
    unsigned calls;
    /**
     * @brief Whether to signal after registering but before returning.
     */
    lh_bool_t race;
    /**
     * @brief Whether to return a deliberately incorrect backend result.
     */
    lh_bool_t mismatch;
};
/**
 * @brief Alias for mock task state.
 */
typedef struct cnor_test_wait cnor_test_wait_t;

/**
 * @brief Model a wait in the first interval and completion on resumption.
 * @param[in,out] context Mock task.
 * @return Finished after a notification, blocked after registration, or error.
 */
static cnor_task_result_t
resume(void *context)
{
    cnor_test_wait_t *task = context;
    ++task->calls;
    if (task->calls > 1u)
    {
        return CNOR_TASK_FINISHED;
    }
    cnor_scheduler_wait_result_t result = cnor_scheduler_wait(task->scheduler, task->event);
    if (result == CNOR_WAIT_READY)
    {
        return CNOR_TASK_FINISHED;
    }
    if (result == CNOR_WAIT_BLOCKED)
    {
        if (task->race && !cnor_scheduler_signal(task->scheduler, task->event))
        {
            return CNOR_TASK_ERROR;
        }
        return task->mismatch ? CNOR_TASK_YIELDED : CNOR_TASK_BLOCKED;
    }
    return CNOR_TASK_ERROR;
}

/**
 * @brief Signal a peer's event from another ready task.
 * @param[in,out] context Mock task context.
 * @return Finished when the signal was delivered, otherwise error.
 */
static cnor_task_result_t
signal_peer(void *context)
{
    cnor_test_wait_t *task = context;
    return cnor_scheduler_signal(task->scheduler, task->event) ? CNOR_TASK_FINISHED
                                                               : CNOR_TASK_ERROR;
}

/**
 * @brief Return blocked without registering an event.
 * @param[in,out] context Unused mock context.
 * @return Deliberately inconsistent BLOCKED result.
 */
static cnor_task_result_t
invalid_block(void *context)
{
    (void)context;
    return CNOR_TASK_BLOCKED;
}

/**
 * @brief Execute the selected event wait test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_event_t event;
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[2];
    cnor_test_wait_t first = {&scheduler, &event, 0, false, false};
    cnor_test_wait_t second = {&scheduler, &event, 0, false, false};
    lh_test_require(test, cnor_event_init(&event));
    lh_test_require(test, cnor_scheduler_init(&scheduler, slots, 2));
    if (!strcmp(selected, "token"))
    {
        lh_test_require(test, !cnor_event_take(&event));
        lh_test_require(test, cnor_event_post(&event) && cnor_event_post(&event));
        lh_test_require(test, cnor_event_take(&event) && !cnor_event_take(&event));
        lh_test_require(test,
                        !cnor_event_init(NULL) && !cnor_event_post(NULL) && !cnor_event_take(NULL));
    }
    else if (!strcmp(selected, "early"))
    {
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &event));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 1 && slots[0].status == CNOR_TASK_COMPLETE &&
                                  !event.pending);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
    }
    else if (!strcmp(selected, "blocked"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slots[0].status == CNOR_TASK_WAITING && slots[0].event == &event);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING &&
                                  first.calls == 1);
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &event));
        lh_test_require(test,
                        slots[0].status == CNOR_TASK_READY && !slots[0].event && !event.pending);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.calls == 2);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
    }
    else if (!strcmp(selected, "peer"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, signal_peer, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slots[0].status == CNOR_TASK_READY &&
                                  slots[1].status == CNOR_TASK_COMPLETE);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.calls == 2);
    }
    else if (!strcmp(selected, "multiple"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &event));
        lh_test_require(test,
                        slots[0].status == CNOR_TASK_READY && slots[1].status == CNOR_TASK_WAITING);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &event));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test,
                        cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE && !event.pending);
    }
    else if (!strcmp(selected, "cancel_waiter"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_has_waiter(&scheduler, &event));
        lh_test_require(test, !cnor_scheduler_remove(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, resume, &first));
        lh_test_require(test, !slots[0].event && slots[0].status == CNOR_TASK_CANCELLED);
        lh_test_require(test, cnor_scheduler_remove(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_has_waiter(&scheduler, &event));
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &event) && !event.pending);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 1 && second.calls == 2 &&
                                  !cnor_scheduler_has_waiter(&scheduler, &event));
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &event) && event.pending);
        lh_test_require(test,
                        cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE && first.calls == 1);
    }
    else if (!strcmp(selected, "race"))
    {
        first.race = true;
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slots[0].status == CNOR_TASK_READY && !event.pending);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.calls == 2);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, cnor_scheduler_wait(&scheduler, &event) == CNOR_WAIT_ERROR);
        lh_test_require(test, !cnor_scheduler_signal(NULL, &event) &&
                                  !cnor_scheduler_signal(&scheduler, NULL));
        lh_test_require(test, cnor_scheduler_add(&scheduler, invalid_block, NULL));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_FAILURE);
        lh_test_require(test, slots[0].status == CNOR_TASK_FAILED);
    }
    else if (!strcmp(selected, "mismatch"))
    {
        first.mismatch = true;
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_FAILURE);
        lh_test_require(test, slots[0].status == CNOR_TASK_FAILED && !slots[0].event);
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &event) && event.pending);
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
    lh_test_entry_initializer("wait", "token", run_case),
    lh_test_entry_initializer("wait", "early", run_case),
    lh_test_entry_initializer("wait", "blocked", run_case),
    lh_test_entry_initializer("wait", "peer", run_case),
    lh_test_entry_initializer("wait", "multiple", run_case),
    lh_test_entry_initializer("wait", "race", run_case),
    lh_test_entry_initializer("wait", "invalid", run_case),
    lh_test_entry_initializer("wait", "mismatch", run_case),
    lh_test_entry_initializer("wait", "cancel_waiter", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
