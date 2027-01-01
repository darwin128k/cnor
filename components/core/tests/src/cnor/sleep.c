/**
 * @file
 * @brief Hosted tests of deadline-to-event sleep composition.
 */
#include "cnor/task/sleep.h"
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include "cnor/time/deadline.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Simulate a stackless task waiting for an armed sleep.
 * @param[in,out] context Sleep descriptor.
 * @return Blocked for a pending wait, finished after notification, or error.
 */
static cnor_task_result_t
resume(void *context)
{
    cnor_sleep_t *sleep = context;
    if (sleep->delivered && !sleep->event.pending && cnor_sleep_finish(sleep))
    {
        return CNOR_TASK_FINISHED;
    }
    cnor_scheduler_wait_result_t result = cnor_scheduler_wait(sleep->scheduler, &sleep->event);
    if (result == CNOR_WAIT_BLOCKED)
    {
        return CNOR_TASK_BLOCKED;
    }
    return result == CNOR_WAIT_READY && cnor_sleep_finish(sleep) ? CNOR_TASK_FINISHED
                                                                 : CNOR_TASK_ERROR;
}

/**
 * @brief Execute the selected sleep test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_sleep_t sleep;
    cnor_deadline_queue_t queue;
    cnor_deadline_slot_t deadline_slots[1];
    cnor_scheduler_t scheduler;
    cnor_task_slot_t task_slots[1];
    lh_test_require(test, cnor_deadline_init(&queue, deadline_slots, 1, 0));
    lh_test_require(test, cnor_scheduler_init(&scheduler, task_slots, 1));
    lh_test_require(test, cnor_sleep_init(&sleep, &queue, &scheduler));
    if (!strcmp(selected, "early"))
    {
        lh_test_require(test, cnor_sleep_arm(&sleep, 2));
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && sleep.event.pending);
        lh_test_require(test, !cnor_sleep_finish(&sleep));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &sleep));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, task_slots[0].status == CNOR_TASK_COMPLETE && !sleep.outstanding);
    }
    else if (!strcmp(selected, "waiting"))
    {
        lh_test_require(test, cnor_sleep_arm(&sleep, 3));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &sleep));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_deadline_advance(&queue, 2));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        lh_test_require(test, cnor_deadline_advance(&queue, 1));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, task_slots[0].status == CNOR_TASK_COMPLETE && sleep.fired == 3);
    }
    else if (!strcmp(selected, "reuse"))
    {
        lh_test_require(test, cnor_sleep_arm(&sleep, 1) && !cnor_sleep_arm(&sleep, 1));
        lh_test_require(test, cnor_deadline_advance(&queue, 1));
        lh_test_require(test, !cnor_sleep_arm(&sleep, 1) && !cnor_sleep_finish(&sleep));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &sleep));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_sleep_arm(&sleep, 2) && sleep.started == 1);
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && sleep.fired == 3);
    }
    else if (!strcmp(selected, "cancel_waiting"))
    {
        lh_test_require(test, cnor_sleep_arm(&sleep, 3));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &sleep));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, !cnor_sleep_cancel(&sleep) && sleep.armed);
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, resume, &sleep));
        lh_test_require(test, cnor_scheduler_remove(&scheduler, resume, &sleep));
        lh_test_require(test, cnor_sleep_cancel(&sleep) && !deadline_slots[0].handler);
        lh_test_require(test, cnor_deadline_advance(&queue, 3) && !sleep.event.pending &&
                                  !sleep.delivered);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, cnor_sleep_arm(&sleep, 1));
        lh_test_require(test, cnor_sleep_cancel(&sleep) && cnor_sleep_cancel(&sleep));
    }
    else if (!strcmp(selected, "cancel_early"))
    {
        lh_test_require(test, cnor_sleep_arm(&sleep, 1));
        lh_test_require(test, cnor_deadline_advance(&queue, 1) && sleep.event.pending);
        lh_test_require(test,
                        cnor_sleep_cancel(&sleep) && !sleep.event.pending && !sleep.outstanding);
        lh_test_require(test, cnor_sleep_arm(&sleep, 2));
        lh_test_require(test, cnor_deadline_advance(&queue, 1) && !sleep.event.pending);
        lh_test_require(test, cnor_deadline_advance(&queue, 1) && sleep.event.pending);
    }
    else if (!strcmp(selected, "cancel_retry"))
    {
        lh_test_require(test, cnor_sleep_arm(&sleep, 2));
        queue.dispatching = true;
        lh_test_require(test,
                        !cnor_sleep_cancel(&sleep) && sleep.armed && deadline_slots[0].handler);
        queue.dispatching = false;
        lh_test_require(test, cnor_sleep_cancel(&sleep) && !deadline_slots[0].handler);
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && !sleep.event.pending);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_sleep_init(NULL, &queue, &scheduler));
        lh_test_require(test, !cnor_sleep_arm(&sleep, 0));
        lh_test_require(test, !cnor_sleep_finish(&sleep));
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
    lh_test_entry_initializer("sleep", "early", run_case),
    lh_test_entry_initializer("sleep", "waiting", run_case),
    lh_test_entry_initializer("sleep", "reuse", run_case),
    lh_test_entry_initializer("sleep", "invalid", run_case),
    lh_test_entry_initializer("sleep", "cancel_waiting", run_case),
    lh_test_entry_initializer("sleep", "cancel_early", run_case),
    lh_test_entry_initializer("sleep", "cancel_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
