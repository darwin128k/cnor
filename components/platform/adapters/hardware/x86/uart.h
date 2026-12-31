/**
 * @file
 * @brief Minimal polling 16550-compatible UART backend.
 */
#ifndef CNOR_X86_UART_H
#define CNOR_X86_UART_H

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

#endif /* CNOR_X86_UART_H */
