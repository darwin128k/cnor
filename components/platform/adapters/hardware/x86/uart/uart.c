/**
 * @file
 * @brief 16550 serial register operations for x86 I/O ports.
 */
#include "adapters/hardware/x86/uart.h"
#include "adapters/hardware/x86/uart/register.h"
#include "adapters/hardware/x86/port.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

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

cnor_bool_t
cnor_x86_uart_write(void *context, const char *data, cnor_size_t size)
{
    cnor_x86_uart_t *uart = context;
    if (!uart || (!data && size))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < size; ++i)
    {
        unsigned polls = CNOR_X86_UART_POLL_LIMIT;
        while (!(cnor_x86_port_read8(uart->base + CNOR_X86_UART_LSR) &
                 CNOR_X86_UART_TRANSMITTER_READY))
        {
            if (!polls--)
            {
                return CNOR_FALSE;
            }
        }
        cnor_x86_port_write8(uart->base + CNOR_X86_UART_DATA, (cnor_uint8_t)data[i]);
    }
    return CNOR_TRUE;
}
