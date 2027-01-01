/**
 * @file
 * @brief Hosted exclusive input notification, waiting and cancellation tests.
 */
#include "cnor/dev/input.h"
#include "cnor/dev/input/wait.h"
#include "cnor/dev/user/input/wait.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_input_t input = {0};
    cnor_dev_input_event_t events[1], event;
    cnor_dev_input_source_t source = {poll, &input}, foreign = {poll, &input};
    cnor_dev_input_notification_t notification = {&source, ready, attach, detach, &input};
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[2];
    cnor_dev_input_wait_t wait, other;
    cnor_test_wait_task_t first = {&wait, &source, 0, 0, 0};
    cnor_test_wait_task_t second = {&wait, &source, 0, 0, 0};
    lh_test_require(test, cnor_dev_input_init(&input.queue, events, 1));
    lh_test_require(test, cnor_scheduler_init(&scheduler, slots, 2));
    lh_test_require(test, cnor_dev_input_wait_init(&wait, &notification, &scheduler));
    lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &first));
    if (!strcmp(selected, "early"))
    {
        lh_test_require(test, push(&input) && ready(&input));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.consumed == 1 && first.blocked == 0);
    }
    else if (!strcmp(selected, "wake"))
    {
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 1 && first.blocked == 1);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING &&
                                  first.calls == 1);
        input.notify(input.subscriber);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING &&
                                  first.calls == 1);
        lh_test_require(test, push(&input));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.calls == 2 && first.consumed == 1);
    }
    else if (!strcmp(selected, "stale"))
    {
        lh_test_require(test, push(&input));
        lh_test_require(test, poll(&input, &event) == CNOR_DEV_INPUT_EVENT);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, first.blocked == 1 &&
                                  cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        lh_test_require(test, push(&input));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.consumed == 1);
    }
    else if (!strcmp(selected, "loss"))
    {
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, push(&input) && !push(&input) && ready(&input));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  first.consumed == 1);
        lh_test_require(test, !ready(&input));
    }
    else if (!strcmp(selected, "cancel"))
    {
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, !cnor_dev_input_wait_close(&wait));
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, resume, &first));
        lh_test_require(test, cnor_scheduler_remove(&scheduler, resume, &first));
        lh_test_require(test, cnor_dev_input_wait_close(&wait) && !input.notify);
        lh_test_require(test, push(&input));
        lh_test_require(test,
                        cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE && first.calls == 1);
        lh_test_require(test, cnor_dev_input_wait_init(&other, &notification, &scheduler));
        second.wait = &other;
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  second.consumed == 1);
        lh_test_require(test, cnor_dev_input_wait_close(&other));
        return;
    }
    else if (!strcmp(selected, "exclusive"))
    {
        lh_test_require(test, !cnor_dev_input_wait_init(&other, &notification, &scheduler));
        lh_test_require(test, cnor_dev_input_wait_for(&wait, &foreign) == CNOR_WAIT_ERROR);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &second));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_FAILURE);
        lh_test_require(test, !second.blocked && first.blocked == 1);
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, resume, &first));
    }
    else if (!strcmp(selected, "detach_retry"))
    {
        input.fail_detach = true;
        lh_test_require(test, !cnor_dev_input_wait_close(&wait) && input.notify);
        input.fail_detach = false;
        lh_test_require(test, cnor_dev_input_wait_close(&wait) && !input.notify);
        lh_test_require(test, cnor_dev_input_wait_close(&wait));
        return;
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, cnor_dev_input_wait_close(&wait) && !input.notify);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("dev.input_wait", "early", run_case),
    lh_test_entry_initializer("dev.input_wait", "wake", run_case),
    lh_test_entry_initializer("dev.input_wait", "stale", run_case),
    lh_test_entry_initializer("dev.input_wait", "loss", run_case),
    lh_test_entry_initializer("dev.input_wait", "cancel", run_case),
    lh_test_entry_initializer("dev.input_wait", "exclusive", run_case),
    lh_test_entry_initializer("dev.input_wait", "detach_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
