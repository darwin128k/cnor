/**
 * @file
 * @brief Compose bounded messages and sticky scheduler notifications.
 */
#include "cnor/ipc/channel.h"
#include "cnor/event.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_ipc_channel_init(cnor_ipc_channel_t *channel, cnor_scheduler_t *scheduler,
                      cnor_uint32_t receiver, cnor_ipc_message_t *slots, cnor_size_t capacity)
{
    if (!channel || !scheduler || !cnor_ipc_init(&channel->mailbox, receiver, slots, capacity))
    {
        return CNOR_FALSE;
    }
    channel->scheduler = scheduler;
    return cnor_event_init(&channel->event);
}

cnor_bool_t
cnor_ipc_channel_send(cnor_ipc_channel_t *channel, cnor_uint32_t sender, cnor_uint32_t value)
{
    return channel && channel->scheduler && cnor_ipc_send(&channel->mailbox, sender, value) &&
           cnor_scheduler_signal(channel->scheduler, &channel->event);
}

cnor_bool_t
cnor_ipc_channel_receive(cnor_ipc_channel_t *channel, cnor_uint32_t receiver,
                         cnor_ipc_message_t *message)
{
    return channel && channel->scheduler && cnor_ipc_receive(&channel->mailbox, receiver, message);
}

cnor_scheduler_wait_result_t
cnor_ipc_channel_wait(cnor_ipc_channel_t *channel, cnor_uint32_t receiver)
{
    if (!channel || !channel->scheduler || receiver != channel->mailbox.receiver)
    {
        return CNOR_WAIT_ERROR;
    }
    if (channel->mailbox.count)
    {
        return CNOR_WAIT_READY;
    }
    /* A posted token may outlive a message already consumed by the receiver. */
    cnor_scheduler_wait_result_t result = cnor_scheduler_wait(channel->scheduler, &channel->event);
    if (result == CNOR_WAIT_READY)
    {
        result = cnor_scheduler_wait(channel->scheduler, &channel->event);
    }
    return result;
}

cnor_bool_t
cnor_ipc_channel_close(cnor_ipc_channel_t *channel, cnor_uint32_t receiver)
{
    if (!channel || !receiver || receiver != channel->mailbox.receiver)
    {
        return CNOR_FALSE;
    }
    if (!channel->scheduler)
    {
        return CNOR_TRUE;
    }
    if (cnor_scheduler_has_waiter(channel->scheduler, &channel->event))
    {
        return CNOR_FALSE;
    }
    (void)cnor_event_take(&channel->event);
    channel->mailbox.count = 0;
    channel->mailbox.head = 0;
    channel->scheduler = CNOR_NULL;
    return CNOR_TRUE;
}
