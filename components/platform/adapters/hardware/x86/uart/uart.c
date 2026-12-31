/**
 * @file
 * @brief 16550 serial register operations for x86 I/O ports.
 */
#include "adapters/hardware/x86/uart.h"
#include "adapters/hardware/x86/uart/register.h"
#include "adapters/hardware/x86/port.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

void
cnor_x86_uart_init(cnor_x86_uart_t *uart)
{
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_IER, CNOR_X86_UART_INTERRUPTS_DISABLED);
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_LCR, CNOR_X86_UART_DLAB);
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_DATA, CNOR_X86_UART_DIVISOR_LOW);
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_IER, CNOR_X86_UART_DIVISOR_HIGH);
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_LCR, CNOR_X86_UART_LINE_8N1);
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_FIFO, CNOR_X86_UART_FIFO_INIT);
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_MCR, CNOR_X86_UART_MCR_INIT);
}

lh_bool_t
cnor_x86_uart_write(void *context, const char *data, lh_usize_t size)
{
    cnor_x86_uart_t *uart = context;
    if (!uart || (!data && size))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < size; ++i)
    {
        unsigned polls = CNOR_X86_UART_POLL_LIMIT;
        while (!(cnor_x86_port_read8(uart->base + CNOR_X86_UART_LSR) &
                 CNOR_X86_UART_TRANSMITTER_READY))
        {
            if (!polls--)
            {
                return lh_bool_false;
            }
        }
        cnor_x86_port_write8(uart->base + CNOR_X86_UART_DATA, (lh_u8_t)data[i]);
    }
    return lh_bool_true;
}

void
cnor_x86_uart_receive_enable(const cnor_x86_uart_t *uart, lh_bool_t enabled)
{
    cnor_x86_port_write8(uart->base + CNOR_X86_UART_IER, enabled
                                                             ? CNOR_X86_UART_INTERRUPTS_RECEIVE
                                                             : CNOR_X86_UART_INTERRUPTS_DISABLED);
}

void
cnor_x86_uart_receive(const cnor_x86_uart_t *uart, cnor_console_input_t *input)
{
    lh_u8_t status = cnor_x86_port_read8(uart->base + CNOR_X86_UART_LSR);
    while (status & CNOR_X86_UART_RECEIVER_READY)
    {
        lh_u8_t byte = cnor_x86_port_read8(uart->base + CNOR_X86_UART_DATA);
        if (status & CNOR_X86_UART_RECEIVER_ERROR)
        {
            (void)cnor_console_input_lose(input);
        }
        else
        {
            (void)cnor_console_input_push(input, (char)byte);
        }
        status = cnor_x86_port_read8(uart->base + CNOR_X86_UART_LSR);
    }
}
