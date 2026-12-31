/**
 * @file
 * @brief Bounded caller-owned mailbox state.
 */
#ifndef CNOR_IPC_STATE_H
#define CNOR_IPC_STATE_H

#include "cnor/ipc/message.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Serialized FIFO for one kernel-owned receiver.
 */
struct cnor_ipc
{
    /**
     * @brief Nonzero receiver identifier.
     */
    lh_u32_t receiver;
    /**
     * @brief Borrowed writable message storage.
     */
    cnor_ipc_message_t *slots;
    /**
     * @brief Message capacity.
     */
    lh_usize_t capacity;
    /**
     * @brief Index of oldest queued message.
     */
    lh_usize_t head;
    /**
     * @brief Number of queued messages.
     */
    lh_usize_t count;
};
/**
 * @brief Alias for bounded IPC mailbox.
 */
typedef struct cnor_ipc cnor_ipc_t;

#endif /* CNOR_IPC_STATE_H */
