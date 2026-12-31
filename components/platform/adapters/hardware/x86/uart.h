/**
 * @file
 * @brief 16550-compatible UART backend: polled output, interrupt-driven input.
 */
#ifndef CNOR_X86_UART_H
#define CNOR_X86_UART_H

#include "cnor/console/input.h"
#include "cnor/console/writer.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief State of one UART instance.
 */
struct cnor_x86_uart
{
    /**
     * @brief I/O port base of the serial controller.
     */
    lh_u16_t base;
};
/**
 * @brief Alias for the named UART structure.
 */
typedef struct cnor_x86_uart cnor_x86_uart_t;

/**
 * @brief Initialize a 16550 UART for 115200 baud, 8N1.
 * @param[in,out] uart Valid borrowed state containing an I/O base.
 */
void
cnor_x86_uart_init(cnor_x86_uart_t *uart);

/**
 * @brief Send bytes by polling the transmitter-ready register.
 * @param[in,out] context Borrowed initialized UART state.
 * @param[in] data Readable data.
 * @param[in] size Byte count.
 * @return true if all bytes were sent, false on invalid input or timeout.
 */
lh_bool_t
cnor_x86_uart_write(void *context, const char *data, lh_usize_t size);

/**
 * @brief Raise an interrupt while received bytes are waiting, or stop raising it.
 * @param[in] uart Borrowed initialized UART state.
 * @param[in] enabled True to raise interrupts, false to stop.
 *
 * Bytes received before the call are kept and raise the interrupt as well.
 * Install the handler and route its source first; mask the route before stopping.
 */
void
cnor_x86_uart_receive_enable(const cnor_x86_uart_t *uart, lh_bool_t enabled);

/**
 * @brief Move every received byte to the queue from the interrupt handler.
 * @param[in] uart Borrowed initialized UART state.
 * @param[in,out] input Initialized queue, serialized by the caller.
 *
 * Runs until the receiver is empty: an edge-triggered controller announces new
 * bytes only after that. A line error or an overrun is recorded as a loss.
 */
void
cnor_x86_uart_receive(const cnor_x86_uart_t *uart, cnor_console_input_t *input);

#endif /* CNOR_X86_UART_H */
