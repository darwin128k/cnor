/**
 * @file
 * @brief Optional mailbox availability notifications with the generic scheduler.
 */
#ifndef CNOR_IPC_CHANNEL_H
#define CNOR_IPC_CHANNEL_H

#include "cnor/ipc/channel/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize one channel before registering its receiver.
 * @param[out] channel Writable inactive channel.
 * @param[in,out] scheduler Initialized borrowed scheduler.
 * @param[in] receiver Nonzero trusted receiver identifier.
 * @param[out] slots Borrowed writable message slots, live until channel is discarded.
 * @param[in] capacity Nonzero message capacity.
 * @return true on valid input.
 *
 * The channel belongs to one receiving task. All operations must be serialized;
 * the channel and scheduler must remain live while a receiver is waiting.
 */
cnor_bool_t
cnor_ipc_channel_init(cnor_ipc_channel_t *channel, cnor_scheduler_t *scheduler,
                      cnor_uint32_t receiver, cnor_ipc_message_t *slots, cnor_size_t capacity);

/**
 * @brief Enqueue a message and notify the receiver, without running it synchronously.
 * @param[in,out] channel Initialized serialized channel.
 * @param[in] sender Trusted nonzero sender identifier.
 * @param[in] value Scalar message.
 * @return true if enqueued, false if invalid or full.
 */
cnor_bool_t
cnor_ipc_channel_send(cnor_ipc_channel_t *channel, cnor_uint32_t sender, cnor_uint32_t value);

/**
 * @brief Dequeue a message for the owning receiver without blocking.
 * @param[in,out] channel Initialized serialized channel.
 * @param[in] receiver Trusted receiver identifier.
 * @param[out] message Writable destination, unchanged on failure.
 * @return true when a message was dequeued.
 */
cnor_bool_t
cnor_ipc_channel_receive(cnor_ipc_channel_t *channel, cnor_uint32_t receiver,
                         cnor_ipc_message_t *message);

/**
 * @brief Wait for a message to become available without consuming it.
 * @param[in,out] channel Initialized serialized channel.
 * @param[in] receiver Trusted receiver identifier of the current task.
 * @return READY if a message exists, BLOCKED if the task must suspend, ERROR otherwise.
 *
 * Only the registered receiver may dequeue. Keep the queue check, wait
 * registration and suspension serialized. After BLOCKED return the scheduler's
 * blocked disposition; on wake the receiver may dequeue.
 */
cnor_scheduler_wait_result_t
cnor_ipc_channel_wait(cnor_ipc_channel_t *channel, cnor_uint32_t receiver);

/**
 * @brief Close an inactive receiver's channel and discard its queued messages.
 * @param[in,out] channel Initialized private mailbox channel.
 * @param[in] receiver Trusted owner identifier.
 * @return true on close or already closed owner; false for denial or live waiters.
 *
 * First detach the owning continuation. Late sends, receives and waits are
 * denied. The channel must remain live until external routing references
 * have been removed; closing does not reclaim the caller's slot storage.
 */
cnor_bool_t
cnor_ipc_channel_close(cnor_ipc_channel_t *channel, cnor_uint32_t receiver);

#endif /* CNOR_IPC_CHANNEL_H */
