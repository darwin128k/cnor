/**
 * @file
 * @brief Independent bounded, nonblocking interprocess mailbox.
 */
#ifndef CNOR_IPC_H
#define CNOR_IPC_H

#include "cnor/ipc/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize a mailbox owned by one trusted receiver.
 * @param[out] mailbox Writable mailbox.
 * @param[in] receiver Nonzero receiver identifier.
 * @param[out] slots Borrowed writable message storage.
 * @param[in] capacity Number of messages that fit.
 * @return true on valid nonempty storage, false otherwise.
 */
cnor_bool_t
cnor_ipc_init(cnor_ipc_t *mailbox, cnor_uint32_t receiver, cnor_ipc_message_t *slots,
              cnor_size_t capacity);

/**
 * @brief Queue a message without blocking or overwriting another message.
 * @param[in,out] mailbox Initialized mailbox, serialized by caller.
 * @param[in] sender Trusted nonzero sender identifier, never supplied by user code.
 * @param[in] value Scalar message payload.
 * @return true on delivery to the queue, false if full or invalid.
 */
cnor_bool_t
cnor_ipc_send(cnor_ipc_t *mailbox, cnor_uint32_t sender, cnor_uint32_t value);

/**
 * @brief Dequeue the oldest message for the mailbox's owner.
 * @param[in,out] mailbox Initialized mailbox, serialized by caller.
 * @param[in] receiver Trusted current caller identifier.
 * @param[out] message Writable result, unchanged on failure.
 * @return true on receipt, false if empty or unauthorized.
 */
cnor_bool_t
cnor_ipc_receive(cnor_ipc_t *mailbox, cnor_uint32_t receiver, cnor_ipc_message_t *message);

#endif /* CNOR_IPC_H */
