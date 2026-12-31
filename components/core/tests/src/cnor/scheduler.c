/**
 * @file
 * @brief Hosted tests of cooperative round-robin scheduling policy.
 */
#include "cnor/scheduler.h"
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
 * @brief Mock task returning a deterministic sequence of outcomes.
 */
struct cnor_test_task
{
    /**
     * @brief Number of execution intervals remaining.
     */
    unsigned remaining;
    /**
     * @brief Number of callback invocations.
     */
    unsigned calls;
    /**
     * @brief Injected failure flag.
     */
    lh_bool_t fail;
    /**
     * @brief Non-null when testing nested scheduler calls.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Whether nested mutations were rejected.
     */
    lh_bool_t nested_rejected;
};
/**
 * @brief Alias for a mock task.
 */
typedef struct cnor_test_task cnor_test_task_t;

/**
 * @brief Simulate one cooperative task interval.
 * @param[in,out] context Mock task state.
 * @return Yielded until intervals are exhausted, finished or injected error.
 */
static cnor_task_result_t
resume(void *context)
{
    cnor_test_task_t *task = context;
    ++task->calls;
    if (task->scheduler)
    {
        task->nested_rejected = cnor_scheduler_step(task->scheduler) == CNOR_SCHEDULER_FAILURE &&
                                !cnor_scheduler_add(task->scheduler, resume, NULL) &&
                                !cnor_scheduler_cancel(task->scheduler, resume, task) &&
                                !cnor_scheduler_remove(task->scheduler, resume, task);
    }
    if (task->fail || !task->remaining)
    {
        return CNOR_TASK_ERROR;
    }
    --task->remaining;
    return task->remaining ? CNOR_TASK_YIELDED : CNOR_TASK_FINISHED;
}

/**
 * @brief Execute the selected scheduler test.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the selected test.
 * @return Zero for success, nonzero for failed or unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_test_task_t first = {2, 0, false, NULL, false};
    cnor_test_task_t second = {3, 0, false, NULL, false};
    cnor_task_slot_t slots[2];
    cnor_scheduler_t scheduler;
    CHECK(argc == 2);
    CHECK(cnor_scheduler_init(&scheduler, slots, 2));
    if (!strcmp(argv[1], "order"))
    {
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.calls == 1 && second.calls == 0);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.calls == 1 && second.calls == 1);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.calls == 2 && slots[0].status == CNOR_TASK_COMPLETE);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(second.calls == 3 && slots[1].status == CNOR_TASK_COMPLETE);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
    }
    else if (!strcmp(argv[1], "empty"))
    {
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        CHECK(cnor_scheduler_step(NULL) == CNOR_SCHEDULER_FAILURE);
        CHECK(!cnor_scheduler_init(&scheduler, slots, 0));
        CHECK(!cnor_scheduler_init(&scheduler, NULL, 2));
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(!cnor_scheduler_add(&scheduler, resume, NULL));
    }
    else if (!strcmp(argv[1], "duplicate"))
    {
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(!cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(!cnor_scheduler_add(&scheduler, NULL, &second));
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
    }
    else if (!strcmp(argv[1], "failure"))
    {
        first.fail = true;
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_FAILURE);
        CHECK(slots[0].status == CNOR_TASK_FAILED);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.calls == 1 && second.calls == 2);
    }
    else if (!strcmp(argv[1], "busy"))
    {
        first.scheduler = &scheduler;
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.nested_rejected && scheduler.count == 1 && !scheduler.busy);
    }
    else if (!strcmp(argv[1], "cancel_ready"))
    {
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(!cnor_scheduler_remove(&scheduler, resume, &first));
        CHECK(cnor_scheduler_cancel(&scheduler, resume, &first));
        CHECK(cnor_scheduler_cancel(&scheduler, resume, &first));
        CHECK(slots[0].status == CNOR_TASK_CANCELLED && !slots[0].event);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && !first.calls &&
              second.calls == 1);
        CHECK(cnor_scheduler_remove(&scheduler, resume, &first));
        CHECK(scheduler.count == 1 && !slots[1].resume && !slots[1].context);
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && second.calls == 2);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && first.calls == 1);
    }
    else if (!strcmp(argv[1], "remove_order"))
    {
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && first.calls == 1);
        CHECK(cnor_scheduler_cancel(&scheduler, resume, &first));
        CHECK(cnor_scheduler_remove(&scheduler, resume, &first));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && second.calls == 1 &&
              first.calls == 1);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && second.calls == 2);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && second.calls == 3);
        CHECK(!cnor_scheduler_cancel(&scheduler, resume, &second));
        CHECK(cnor_scheduler_remove(&scheduler, resume, &second) && !scheduler.count);
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && first.calls == 2);
        CHECK(cnor_scheduler_remove(&scheduler, resume, &first));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
    }
    else if (!strcmp(argv[1], "single"))
    {
        CHECK(cnor_scheduler_add(&scheduler, resume, &first));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(slots[0].status == CNOR_TASK_READY);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(slots[0].status == CNOR_TASK_COMPLETE);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && second.calls == 1);
    }
    else
    {
        return 2;
    }
    return 0;
}
