/**
 * @file
 * @brief Caller-owned mailbox and scheduler notification binding.
 */
#ifndef CNOR_IPC_CHANNEL_STATE_H
#define CNOR_IPC_CHANNEL_STATE_H

#include "cnor/ipc.h"
#include "cnor/scheduler.h"

/**
 * @brief One serialized queue with exactly one receiving task.
 */
struct cnor_ipc_channel
{
    /**
     * @brief Owned bounded mailbox.
     */
    cnor_ipc_t mailbox;
    /**
     * @brief Owned notification for message availability.
     */
    cnor_event_t event;
    /**
     * @brief Borrowed scheduler used by the receiver and senders.
     */
    cnor_scheduler_t *scheduler;
};
/**
 * @brief Alias for the optional blocking availability channel.
 */
typedef struct cnor_ipc_channel cnor_ipc_channel_t;

#endif /* CNOR_IPC_CHANNEL_STATE_H */
