/**
 * @file
 * @brief Hosted channel notification and scheduler wait integration tests.
 */
#include "cnor/ipc/channel.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Stop the test when an assertion fails.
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
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slot;
    cnor_ipc_channel_t channel;
    cnor_ipc_message_t message;
    CHECK(cnor_scheduler_init(&scheduler, &slot, 1));
    CHECK(cnor_ipc_channel_init(&channel, &scheduler, 1, &message, 1));
    CHECK(cnor_scheduler_add(&scheduler, receive, &channel));
    if (!strcmp(argv[1], "early"))
    {
        CHECK(cnor_ipc_channel_send(&channel, 2, 42));
        CHECK(!cnor_ipc_channel_send(&channel, 2, 99));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(slot.status == CNOR_TASK_COMPLETE);
    }
    else if (!strcmp(argv[1], "blocked") || !strcmp(argv[1], "stale"))
    {
        if (!strcmp(argv[1], "stale"))
        {
            cnor_ipc_message_t old;
            CHECK(cnor_ipc_channel_send(&channel, 2, 11));
            CHECK(cnor_ipc_channel_receive(&channel, 1, &old) && old.value == 11);
        }
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(slot.status == CNOR_TASK_WAITING);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        CHECK(cnor_ipc_channel_send(&channel, 2, 42) && slot.status == CNOR_TASK_READY);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(slot.status == CNOR_TASK_COMPLETE);
    }
    else if (!strcmp(argv[1], "close_waiting"))
    {
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(!cnor_ipc_channel_close(&channel, 1));
        CHECK(cnor_scheduler_cancel(&scheduler, receive, &channel));
        CHECK(cnor_scheduler_remove(&scheduler, receive, &channel));
        CHECK(cnor_ipc_channel_close(&channel, 1) && cnor_ipc_channel_close(&channel, 1));
        CHECK(!cnor_ipc_channel_send(&channel, 2, 42));
        CHECK(!cnor_ipc_channel_receive(&channel, 1, &message));
        CHECK(cnor_ipc_channel_wait(&channel, 1) == CNOR_WAIT_ERROR);
    }
    else if (!strcmp(argv[1], "close_queued"))
    {
        CHECK(cnor_ipc_channel_send(&channel, 2, 42));
        CHECK(!cnor_ipc_channel_close(&channel, 2));
        CHECK(cnor_scheduler_cancel(&scheduler, receive, &channel));
        CHECK(cnor_scheduler_remove(&scheduler, receive, &channel));
        CHECK(cnor_ipc_channel_close(&channel, 1));
        CHECK(!channel.mailbox.count && !channel.event.pending);
        CHECK(!cnor_ipc_channel_send(&channel, 2, 42));
    }
    else if (!strcmp(argv[1], "denied"))
    {
        CHECK(cnor_ipc_channel_wait(&channel, 2) == CNOR_WAIT_ERROR);
        CHECK(cnor_ipc_channel_send(&channel, 2, 42));
        CHECK(!cnor_ipc_channel_receive(&channel, 2, &message));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(slot.status == CNOR_TASK_COMPLETE);
    }
    else
    {
        return 2;
    }
    CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
    return 0;
}
