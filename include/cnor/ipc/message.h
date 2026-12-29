/**
 * @file
 * @brief Fixed scalar IPC message.
 */
#ifndef CNOR_IPC_MESSAGE_H
#define CNOR_IPC_MESSAGE_H
#include <stdint.h>

/**
 * @brief Kernel-authenticated sender and scalar payload.
 */
struct cnor_ipc_message
{
    /**
     * @brief Trusted nonzero sender identifier.
     */
    uint32_t sender;
    /**
     * @brief Scalar payload.
     */
    uint32_t value;
};
/**
 * @brief Alias for IPC message.
 */
typedef struct cnor_ipc_message cnor_ipc_message_t;
#endif
