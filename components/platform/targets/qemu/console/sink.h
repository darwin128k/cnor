/**
 * @file
 * @brief Destination of received serial bytes.
 */
#ifndef CNOR_QEMU_CONSOLE_SINK_H
#define CNOR_QEMU_CONSOLE_SINK_H

#include "cnor/console/input.h"

/**
 * @brief Announce received bytes from the serial interrupt.
 * @param[in,out] context Borrowed consumer state.
 */
typedef void (*cnor_qemu_sink_notify_fn_t)(void *context);

/**
 * @brief Borrowed queue and the notification that follows its filling.
 */
struct cnor_qemu_sink
{
    /**
     * @brief Queue that the interrupt handler fills.
     */
    cnor_console_input_t *input;
    /**
     * @brief Required notification, called with IRQs masked.
     */
    cnor_qemu_sink_notify_fn_t notify;
    /**
     * @brief Borrowed consumer state.
     */
    void *context;
};
/**
 * @brief Alias for a serial destination.
 */
typedef struct cnor_qemu_sink cnor_qemu_sink_t;

#endif /* CNOR_QEMU_CONSOLE_SINK_H */
