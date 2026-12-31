/**
 * @file
 * @brief Named 16550 UART registers and settings.
 */
#ifndef CNOR_X86_UART_REGISTER_H
#define CNOR_X86_UART_REGISTER_H

/**
 * @brief Data register or divisor low byte.
 */
#ifndef CNOR_X86_UART_DATA
#    define CNOR_X86_UART_DATA 0u
#endif /* CNOR_X86_UART_DATA */

/**
 * @brief Interrupt enable register or divisor high byte.
 */
#ifndef CNOR_X86_UART_IER
#    define CNOR_X86_UART_IER 1u
#endif /* CNOR_X86_UART_IER */

/**
 * @brief FIFO control register.
 */
#ifndef CNOR_X86_UART_FIFO
#    define CNOR_X86_UART_FIFO 2u
#endif /* CNOR_X86_UART_FIFO */

/**
 * @brief Line control register.
 */
#ifndef CNOR_X86_UART_LCR
#    define CNOR_X86_UART_LCR 3u
#endif /* CNOR_X86_UART_LCR */

/**
 * @brief Modem control register.
 */
#ifndef CNOR_X86_UART_MCR
#    define CNOR_X86_UART_MCR 4u
#endif /* CNOR_X86_UART_MCR */

/**
 * @brief Line status register.
 */
#ifndef CNOR_X86_UART_LSR
#    define CNOR_X86_UART_LSR 5u
#endif /* CNOR_X86_UART_LSR */

/**
 * @brief Divisor latch access bit.
 */
#ifndef CNOR_X86_UART_DLAB
#    define CNOR_X86_UART_DLAB 0x80u
#endif /* CNOR_X86_UART_DLAB */

/**
 * @brief 115200 baud divisor low byte.
 */
#ifndef CNOR_X86_UART_DIVISOR_LOW
#    define CNOR_X86_UART_DIVISOR_LOW 1u
#endif /* CNOR_X86_UART_DIVISOR_LOW */

/**
 * @brief 115200 baud divisor high byte.
 */
#ifndef CNOR_X86_UART_DIVISOR_HIGH
#    define CNOR_X86_UART_DIVISOR_HIGH 0u
#endif /* CNOR_X86_UART_DIVISOR_HIGH */

/**
 * @brief Eight data bits, no parity, one stop bit.
 */
#ifndef CNOR_X86_UART_LINE_8N1
#    define CNOR_X86_UART_LINE_8N1 0x03u
#endif /* CNOR_X86_UART_LINE_8N1 */

/**
 * @brief Enable and clear FIFO with high receive threshold.
 */
#ifndef CNOR_X86_UART_FIFO_INIT
#    define CNOR_X86_UART_FIFO_INIT 0xC7u
#endif /* CNOR_X86_UART_FIFO_INIT */

/**
 * @brief Assert DTR, RTS, and OUT2.
 */
#ifndef CNOR_X86_UART_MCR_INIT
#    define CNOR_X86_UART_MCR_INIT 0x0Bu
#endif /* CNOR_X86_UART_MCR_INIT */

/**
 * @brief Transmitter holding register empty bit.
 */
#ifndef CNOR_X86_UART_TRANSMITTER_READY
#    define CNOR_X86_UART_TRANSMITTER_READY 0x20u
#endif /* CNOR_X86_UART_TRANSMITTER_READY */

/**
 * @brief Maximum status reads before a write fails.
 */
#ifndef CNOR_X86_UART_POLL_LIMIT
#    define CNOR_X86_UART_POLL_LIMIT 100000u
#endif /* CNOR_X86_UART_POLL_LIMIT */

/**
 * @brief Received data ready bit.
 */
#ifndef CNOR_X86_UART_RECEIVER_READY
#    define CNOR_X86_UART_RECEIVER_READY 0x01u
#endif /* CNOR_X86_UART_RECEIVER_READY */

/**
 * @brief Overrun, parity, framing and break bits of the line status.
 */
#ifndef CNOR_X86_UART_RECEIVER_ERROR
#    define CNOR_X86_UART_RECEIVER_ERROR 0x1Eu
#endif /* CNOR_X86_UART_RECEIVER_ERROR */

/**
 * @brief Enable the received data and receive timeout interrupt.
 */
#ifndef CNOR_X86_UART_INTERRUPTS_RECEIVE
#    define CNOR_X86_UART_INTERRUPTS_RECEIVE 0x01u
#endif /* CNOR_X86_UART_INTERRUPTS_RECEIVE */

/**
 * @brief Disable UART interrupts.
 */
#ifndef CNOR_X86_UART_INTERRUPTS_DISABLED
#    define CNOR_X86_UART_INTERRUPTS_DISABLED 0u
#endif /* CNOR_X86_UART_INTERRUPTS_DISABLED */

#endif /* CNOR_X86_UART_REGISTER_H */
