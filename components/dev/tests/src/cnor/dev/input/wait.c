/**
 * @file
 * @brief Hosted exclusive input notification, waiting and cancellation tests.
 */
#include "cnor/dev/input.h"
#include "cnor/dev/input/wait.h"
#include "cnor/dev/user/input/wait.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Fail the current test at the assertion site.
 * @param[in] condition Test assertion.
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
 * @brief Simulated serialized input provider and its exclusive subscriber.
 */
struct cnor_test_input
{
    /**
     * @brief Portable bounded event queue.
     */
    cnor_dev_input_t queue;
    /**
     * @brief Currently subscribed callback.
     */
    cnor_dev_input_notify_fn_t notify;
    /**
     * @brief Borrowed subscriber context.
     */
    void *subscriber;
    /**
     * @brief Inject temporary detach failure.
     */
    lh_bool_t fail_detach;
};
/**
 * @brief Alias for one simulated provider.
 */
typedef struct cnor_test_input cnor_test_input_t;

/**
 * @brief Read queued input.
 * @param[in,out] context Simulated provider.
 * @param[out] event Writable event.
 * @return Queue status.
 */
static cnor_dev_input_status_t
poll(void *context, cnor_dev_input_event_t *event)
{
    cnor_test_input_t *input = context;
    return cnor_dev_input_poll(&input->queue, event);
}

/**
 * @brief Check readiness without consuming an event.
 * @param[in,out] context Simulated provider.
 * @return True when readable.
 */
static lh_bool_t
ready(void *context)
{
    cnor_test_input_t *input = context;
    return cnor_dev_input_ready(&input->queue);
}

/**
 * @brief Attach exclusive readiness callback.
 * @param[in,out] context Simulated provider.
 * @param[in] notify Required subscriber callback.
 * @param[in,out] subscriber Borrowed subscriber state.
 * @return true when attached.
 */
static lh_bool_t
attach(void *context, cnor_dev_input_notify_fn_t notify, void *subscriber)
{
    cnor_test_input_t *input = context;
    if (input->notify || !notify)
    {
        return false;
    }
    input->notify = notify;
    input->subscriber = subscriber;
    return true;
}

/**
 * @brief Detach only the matching binding.
 * @param[in,out] context Simulated provider.
 * @param[in] notify Matching callback.
 * @param[in,out] subscriber Matching subscriber state.
 * @return true once detached.
 */
static lh_bool_t
detach(void *context, cnor_dev_input_notify_fn_t notify, void *subscriber)
{
    cnor_test_input_t *input = context;
    if (input->fail_detach || input->notify != notify || input->subscriber != subscriber)
    {
        return false;
    }
    input->notify = NULL;
    input->subscriber = NULL;
    return true;
}

/**
 * @brief Simulate an actual producer transition and readability notification.
 * @param[in,out] input Initialized provider.
 * @return true if queued, false when overflow marks loss.
 */
static lh_bool_t
push(cnor_test_input_t *input)
{
    cnor_dev_input_event_t event = {CNOR_DEV_INPUT_KEY_UP, CNOR_DEV_INPUT_ACTION_PRESS};
    lh_bool_t queued = cnor_dev_input_push(&input->queue, &event);
    if (input->notify && ready(input))
    {
        input->notify(input->subscriber);
    }
    return queued;
}

/**
 * @brief One test task that records wait dispositions and consumes input after wake.
 */
struct cnor_test_wait_task
{
    /**
     * @brief Borrowed exclusive wait binding.
     */
    cnor_dev_input_wait_t *wait;
    /**
     * @brief Borrowed input source to wait on.
     */
    const cnor_dev_input_source_t *source;
    /**
     * @brief Count of scheduler intervals.
     */
    unsigned calls;
    /**
     * @brief Number of blocking registrations.
     */
    unsigned blocked;
    /**
     * @brief Number of consumed events or loss indications.
     */
    unsigned consumed;
};
/**
 * @brief Alias for test task state.
 */
typedef struct cnor_test_wait_task cnor_test_wait_task_t;

/**
 * @brief Execute the same typed bridge used by the user syscall.
 * @param[in,out] context Test task state.
 * @return Native disposition corresponding to the wait result.
 */
static cnor_task_result_t
resume(void *context)
{
    cnor_test_wait_task_t *task = context;
    ++task->calls;
    cnor_syscall_result_t result = cnor_dev_user_input_wait(task->wait, task->source);
    if (result.status != CNOR_SYSCALL_OK)
    {
        return CNOR_TASK_ERROR;
    }
    if (result.action == CNOR_SYSCALL_BLOCK)
    {
        ++task->blocked;
        return CNOR_TASK_BLOCKED;
    }
    cnor_dev_input_event_t event;
    cnor_dev_input_status_t status = task->source->poll(task->source->context, &event);
    if (status == CNOR_DEV_INPUT_EVENT || status == CNOR_DEV_INPUT_LOST)
    {
        ++task->consumed;
        return CNOR_TASK_FINISHED;
    }
    return CNOR_TASK_ERROR;
}

/**
 * @brief Execute a selected readiness and lifetime test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    cnor_test_input_t input = {0};
    cnor_dev_input_event_t events[1], event;
    cnor_dev_input_source_t source = {poll, &input}, foreign = {poll, &input};
    cnor_dev_input_notification_t notification = {&source, ready, attach, detach, &input};
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[2];
    cnor_dev_input_wait_t wait, other;
    cnor_test_wait_task_t first = {&wait, &source, 0, 0, 0};
    cnor_test_wait_task_t second = {&wait, &source, 0, 0, 0};
    CHECK(cnor_dev_input_init(&input.queue, events, 1));
    CHECK(cnor_scheduler_init(&scheduler, slots, 2));
    CHECK(cnor_dev_input_wait_init(&wait, &notification, &scheduler));
    CHECK(cnor_scheduler_add(&scheduler, resume, &first));
    if (!strcmp(argv[1], "early"))
    {
        CHECK(push(&input) && ready(&input));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.consumed == 1 && first.blocked == 0);
    }
    else if (!strcmp(argv[1], "wake"))
    {
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.calls == 1 && first.blocked == 1);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING && first.calls == 1);
        input.notify(input.subscriber);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING && first.calls == 1);
        CHECK(push(&input));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.calls == 2 && first.consumed == 1);
    }
    else if (!strcmp(argv[1], "stale"))
    {
        CHECK(push(&input));
        CHECK(poll(&input, &event) == CNOR_DEV_INPUT_EVENT);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(first.blocked == 1 && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        CHECK(push(&input));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && first.consumed == 1);
    }
    else if (!strcmp(argv[1], "loss"))
    {
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(push(&input) && !push(&input) && ready(&input));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && first.consumed == 1);
        CHECK(!ready(&input));
    }
    else if (!strcmp(argv[1], "cancel"))
    {
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(!cnor_dev_input_wait_close(&wait));
        CHECK(cnor_scheduler_cancel(&scheduler, resume, &first));
        CHECK(cnor_scheduler_remove(&scheduler, resume, &first));
        CHECK(cnor_dev_input_wait_close(&wait) && !input.notify);
        CHECK(push(&input));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE && first.calls == 1);
        CHECK(cnor_dev_input_wait_init(&other, &notification, &scheduler));
        second.wait = &other;
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && second.consumed == 1);
        CHECK(cnor_dev_input_wait_close(&other));
        return 0;
    }
    else if (!strcmp(argv[1], "exclusive"))
    {
        CHECK(!cnor_dev_input_wait_init(&other, &notification, &scheduler));
        CHECK(cnor_dev_input_wait_for(&wait, &foreign) == CNOR_WAIT_ERROR);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_scheduler_add(&scheduler, resume, &second));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_FAILURE);
        CHECK(!second.blocked && first.blocked == 1);
        CHECK(cnor_scheduler_cancel(&scheduler, resume, &first));
    }
    else if (!strcmp(argv[1], "detach_retry"))
    {
        input.fail_detach = true;
        CHECK(!cnor_dev_input_wait_close(&wait) && input.notify);
        input.fail_detach = false;
        CHECK(cnor_dev_input_wait_close(&wait) && !input.notify);
        CHECK(cnor_dev_input_wait_close(&wait));
        return 0;
    }
    else
    {
        return 2;
    }
    CHECK(cnor_dev_input_wait_close(&wait) && !input.notify);
    return 0;
}
