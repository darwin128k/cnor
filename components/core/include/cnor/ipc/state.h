/**
 * @file
 * @brief Bounded caller-owned mailbox state.
 */
#ifndef CNOR_IPC_STATE_H
#define CNOR_IPC_STATE_H

#include "cnor/ipc/message.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Serialized FIFO for one kernel-owned receiver.
 */
struct cnor_ipc
{
    /**
     * @brief Nonzero receiver identifier.
     */
    lh_uint32_t receiver;
    /**
     * @brief Borrowed writable message storage.
     */
    cnor_ipc_message_t *slots;
    /**
     * @brief Message capacity.
     */
    lh_size_t capacity;
    /**
     * @brief Index of oldest queued message.
     */
    lh_size_t head;
    /**
     * @brief Number of queued messages.
     */
    lh_size_t count;
};
/**
 * @brief Alias for bounded IPC mailbox.
 */
typedef struct cnor_ipc cnor_ipc_t;

#endif /* CNOR_IPC_STATE_H */
