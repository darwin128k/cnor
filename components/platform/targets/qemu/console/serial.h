/**
 * @file
 * @brief Board binding of a serial receiver for the common console probe.
 */
#ifndef CNOR_QEMU_CONSOLE_SERIAL_H
#define CNOR_QEMU_CONSOLE_SERIAL_H

#include "targets/qemu/console/sink.h"
#include "lh/core/bool.h"

/**
 * @brief Bind the serial interrupt and start to receive.
 * @param[in,out] context Board-owned receiver state.
 * @param[in] sink Destination, live until the receiver stops.
 * @return true when receiving, false with nothing bound.
 *
 * Call with IRQs masked.
 */
typedef lh_bool_t (*cnor_qemu_serial_start_fn_t)(void *context, const cnor_qemu_sink_t *sink);

/**
 * @brief Stop receiving and release the interrupt with IRQs masked.
 * @param[in,out] context Board-owned receiver state.
 */
typedef void (*cnor_qemu_serial_stop_fn_t)(void *context);

/**
 * @brief Borrowed serial receiver operations.
 */
struct cnor_qemu_serial
{
    /**
     * @brief Required start operation.
     */
    cnor_qemu_serial_start_fn_t start;
    /**
     * @brief Required stop operation.
     */
    cnor_qemu_serial_stop_fn_t stop;
    /**
     * @brief Board-owned receiver state.
     */
    void *context;
};
/**
 * @brief Alias for the serial receiver binding.
 */
typedef struct cnor_qemu_serial cnor_qemu_serial_t;

#endif /* CNOR_QEMU_CONSOLE_SERIAL_H */
