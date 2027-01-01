/**
 * @file
 * @brief Hosted channel notification and scheduler wait integration tests.
 */
#include "cnor/ipc/channel.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Receive one scalar after an optional scheduler wait.
 * @param[in,out] context Initialized channel owned by receiver 1.
 * @return Generic task disposition.
 */
static cnor_task_result_t
receive(void *context)
{
    cnor_ipc_channel_t *channel = context;
    cnor_scheduler_wait_result_t result = cnor_ipc_channel_wait(channel, 1);
    if (result == CNOR_WAIT_BLOCKED)
    {
        return CNOR_TASK_BLOCKED;
    }
    cnor_ipc_message_t message;
    return result == CNOR_WAIT_READY && cnor_ipc_channel_receive(channel, 1, &message) &&
                   message.sender == 2 && message.value == 42
               ? CNOR_TASK_FINISHED
               : CNOR_TASK_ERROR;
}

/**
 * @brief Execute the selected channel test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slot;
    cnor_ipc_channel_t channel;
    cnor_ipc_message_t message;
    lh_test_require(test, cnor_scheduler_init(&scheduler, &slot, 1));
    lh_test_require(test, cnor_ipc_channel_init(&channel, &scheduler, 1, &message, 1));
    lh_test_require(test, cnor_scheduler_add(&scheduler, receive, &channel));
    if (!strcmp(selected, "early"))
    {
        lh_test_require(test, cnor_ipc_channel_send(&channel, 2, 42));
        lh_test_require(test, !cnor_ipc_channel_send(&channel, 2, 99));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slot.status == CNOR_TASK_COMPLETE);
    }
    else if (!strcmp(selected, "blocked") || !strcmp(selected, "stale"))
    {
        if (!strcmp(selected, "stale"))
        {
            cnor_ipc_message_t old;
            lh_test_require(test, cnor_ipc_channel_send(&channel, 2, 11));
            lh_test_require(test, cnor_ipc_channel_receive(&channel, 1, &old) && old.value == 11);
        }
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slot.status == CNOR_TASK_WAITING);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        lh_test_require(test,
                        cnor_ipc_channel_send(&channel, 2, 42) && slot.status == CNOR_TASK_READY);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slot.status == CNOR_TASK_COMPLETE);
    }
    else if (!strcmp(selected, "close_waiting"))
    {
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, !cnor_ipc_channel_close(&channel, 1));
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, receive, &channel));
        lh_test_require(test, cnor_scheduler_remove(&scheduler, receive, &channel));
        lh_test_require(test,
                        cnor_ipc_channel_close(&channel, 1) && cnor_ipc_channel_close(&channel, 1));
        lh_test_require(test, !cnor_ipc_channel_send(&channel, 2, 42));
        lh_test_require(test, !cnor_ipc_channel_receive(&channel, 1, &message));
        lh_test_require(test, cnor_ipc_channel_wait(&channel, 1) == CNOR_WAIT_ERROR);
    }
    else if (!strcmp(selected, "close_queued"))
    {
        lh_test_require(test, cnor_ipc_channel_send(&channel, 2, 42));
        lh_test_require(test, !cnor_ipc_channel_close(&channel, 2));
        lh_test_require(test, cnor_scheduler_cancel(&scheduler, receive, &channel));
        lh_test_require(test, cnor_scheduler_remove(&scheduler, receive, &channel));
        lh_test_require(test, cnor_ipc_channel_close(&channel, 1));
        lh_test_require(test, !channel.mailbox.count && !channel.event.pending);
        lh_test_require(test, !cnor_ipc_channel_send(&channel, 2, 42));
    }
    else if (!strcmp(selected, "denied"))
    {
        lh_test_require(test, cnor_ipc_channel_wait(&channel, 2) == CNOR_WAIT_ERROR);
        lh_test_require(test, cnor_ipc_channel_send(&channel, 2, 42));
        lh_test_require(test, !cnor_ipc_channel_receive(&channel, 2, &message));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, slot.status == CNOR_TASK_COMPLETE);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("channel", "early", run_case),
    lh_test_entry_initializer("channel", "blocked", run_case),
    lh_test_entry_initializer("channel", "stale", run_case),
    lh_test_entry_initializer("channel", "denied", run_case),
    lh_test_entry_initializer("channel", "close_waiting", run_case),
    lh_test_entry_initializer("channel", "close_queued", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
