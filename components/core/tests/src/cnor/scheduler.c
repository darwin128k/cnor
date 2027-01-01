/**
 * @file
 * @brief Hosted tests of cooperative round-robin scheduling policy.
 */
#include "cnor/scheduler.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_task_t first = {2, 0, false, NULL, false};
    cnor_test_task_t second = {3, 0, false, NULL, false};
    cnor_task_slot_t slots[2];
    cnor_scheduler_t scheduler;
    lh_test_require(test, cnor_scheduler_init(&scheduler, slots, 2));
    if (!strcmp(selected, "order"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 1 && second.calls == 0);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 1 && second.calls == 1);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 2 && slots[0].status == CNOR_TASK_COMPLETE);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, second.calls == 3 && slots[1].status == CNOR_TASK_COMPLETE);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
    }
    else if (!strcmp(selected, "empty"))
    {
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, cnor_scheduler_step(NULL) == CNOR_SCHEDULER_FAILURE);
        lh_test_require(test, !cnor_scheduler_init(&scheduler, slots, 0));
        lh_test_require(test, !cnor_scheduler_init(&scheduler, NULL, 2));
    }
    else if (!strcmp(selected, "capacity"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, !cnor_scheduler_add(&scheduler, resume, NULL));
    }
    else if (!strcmp(selected, "duplicate"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, !cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, !cnor_scheduler_add(&scheduler, NULL, &second));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
    }
    else if (!strcmp(selected, "failure"))
    {
        first.fail = true;
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_FAILURE);
        lh_test_require(test, slots[0].status == CNOR_TASK_FAILED);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 1 && second.calls == 2);
    }
    else if (!strcmp(selected, "busy"))
    {
        first.scheduler = &scheduler;
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.nested_rejected && scheduler.count == 1 && !scheduler.busy);
    }
    else if (!strcmp(selected, "cancel_ready"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, !cnor_scheduler_remove(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, resume, &first));
        lh_test_require(test, slots[0].status == CNOR_TASK_CANCELLED && !slots[0].event);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  !first.calls && second.calls == 1);
        lh_test_require(test, cnor_scheduler_remove(&scheduler, resume, &first));
        lh_test_require(test, scheduler.count == 1 && !slots[1].resume && !slots[1].context);
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  second.calls == 2);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.calls == 1);
    }
    else if (!strcmp(selected, "remove_order"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.calls == 1);
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_remove(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  second.calls == 1 && first.calls == 1);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  second.calls == 2);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  second.calls == 3);
        lh_test_require(test, !cnor_scheduler_cancel(&scheduler, resume, &second));
        lh_test_require(test,
                        cnor_scheduler_remove(&scheduler, resume, &second) && !scheduler.count);
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.calls == 2);
        lh_test_require(test, cnor_scheduler_remove(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
    }
    else if (!strcmp(selected, "single"))
    {
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slots[0].status == CNOR_TASK_READY);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slots[0].status == CNOR_TASK_COMPLETE);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  second.calls == 1);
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
    lh_test_entry_initializer("scheduler", "order", run_case),
    lh_test_entry_initializer("scheduler", "empty", run_case),
    lh_test_entry_initializer("scheduler", "capacity", run_case),
    lh_test_entry_initializer("scheduler", "duplicate", run_case),
    lh_test_entry_initializer("scheduler", "failure", run_case),
    lh_test_entry_initializer("scheduler", "busy", run_case),
    lh_test_entry_initializer("scheduler", "single", run_case),
    lh_test_entry_initializer("scheduler", "cancel_ready", run_case),
    lh_test_entry_initializer("scheduler", "remove_order", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
