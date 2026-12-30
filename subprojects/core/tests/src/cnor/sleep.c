/**
 * @file
 * @brief Hosted tests of deadline-to-event sleep composition.
 */
#include "cnor/task/sleep.h"
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include "cnor/time/deadline.h"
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
 * @param[in] argc Argument count.
 * @param[in] argv Test-name argument.
 * @return Zero for success, nonzero otherwise.
 */
int
main(int argc, char **argv)
{
    cnor_sleep_t sleep;
    cnor_deadline_queue_t queue;
    cnor_deadline_slot_t deadline_slots[1];
    cnor_scheduler_t scheduler;
    cnor_task_slot_t task_slots[1];
    CHECK(argc == 2);
    CHECK(cnor_deadline_init(&queue, deadline_slots, 1, 0));
    CHECK(cnor_scheduler_init(&scheduler, task_slots, 1));
    CHECK(cnor_sleep_init(&sleep, &queue, &scheduler));
    if (!strcmp(argv[1], "early"))
    {
        CHECK(cnor_sleep_arm(&sleep, 2));
        CHECK(cnor_deadline_advance(&queue, 2) && sleep.event.pending);
        CHECK(!cnor_sleep_finish(&sleep));
        CHECK(cnor_scheduler_add(&scheduler, resume, &sleep));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(task_slots[0].status == CNOR_TASK_COMPLETE && !sleep.outstanding);
    }
    else if (!strcmp(argv[1], "waiting"))
    {
        CHECK(cnor_sleep_arm(&sleep, 3));
        CHECK(cnor_scheduler_add(&scheduler, resume, &sleep));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_deadline_advance(&queue, 2));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        CHECK(cnor_deadline_advance(&queue, 1));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(task_slots[0].status == CNOR_TASK_COMPLETE && sleep.fired == 3);
    }
    else if (!strcmp(argv[1], "reuse"))
    {
        CHECK(cnor_sleep_arm(&sleep, 1) && !cnor_sleep_arm(&sleep, 1));
        CHECK(cnor_deadline_advance(&queue, 1));
        CHECK(!cnor_sleep_arm(&sleep, 1) && !cnor_sleep_finish(&sleep));
        CHECK(cnor_scheduler_add(&scheduler, resume, &sleep));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_sleep_arm(&sleep, 2) && sleep.started == 1);
        CHECK(cnor_deadline_advance(&queue, 2) && sleep.fired == 3);
    }
    else if (!strcmp(argv[1], "cancel_waiting"))
    {
        CHECK(cnor_sleep_arm(&sleep, 3));
        CHECK(cnor_scheduler_add(&scheduler, resume, &sleep));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(!cnor_sleep_cancel(&sleep) && sleep.armed);
        CHECK(cnor_scheduler_cancel(&scheduler, resume, &sleep));
        CHECK(cnor_scheduler_remove(&scheduler, resume, &sleep));
        CHECK(cnor_sleep_cancel(&sleep) && !deadline_slots[0].handler);
        CHECK(cnor_deadline_advance(&queue, 3) && !sleep.event.pending && !sleep.delivered);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        CHECK(cnor_sleep_arm(&sleep, 1));
        CHECK(cnor_sleep_cancel(&sleep) && cnor_sleep_cancel(&sleep));
    }
    else if (!strcmp(argv[1], "cancel_early"))
    {
        CHECK(cnor_sleep_arm(&sleep, 1));
        CHECK(cnor_deadline_advance(&queue, 1) && sleep.event.pending);
        CHECK(cnor_sleep_cancel(&sleep) && !sleep.event.pending && !sleep.outstanding);
        CHECK(cnor_sleep_arm(&sleep, 2));
        CHECK(cnor_deadline_advance(&queue, 1) && !sleep.event.pending);
        CHECK(cnor_deadline_advance(&queue, 1) && sleep.event.pending);
    }
    else if (!strcmp(argv[1], "cancel_retry"))
    {
        CHECK(cnor_sleep_arm(&sleep, 2));
        queue.dispatching = true;
        CHECK(!cnor_sleep_cancel(&sleep) && sleep.armed && deadline_slots[0].handler);
        queue.dispatching = false;
        CHECK(cnor_sleep_cancel(&sleep) && !deadline_slots[0].handler);
        CHECK(cnor_deadline_advance(&queue, 2) && !sleep.event.pending);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_sleep_init(NULL, &queue, &scheduler));
        CHECK(!cnor_sleep_arm(&sleep, 0));
        CHECK(!cnor_sleep_finish(&sleep));
    }
    else
    {
        return 2;
    }
    return 0;
}
