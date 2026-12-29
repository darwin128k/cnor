/**
 * @file
 * @brief PL011 register offsets and control bits.
 */
#ifndef CNOR_ARM_PL011_REGISTER_H
#define CNOR_ARM_PL011_REGISTER_H

/**
 * @brief Transmit data register byte offset.
 */
#ifndef CNOR_PL011_DATA
#    define CNOR_PL011_DATA 0x00u
#endif

/**
 * @brief Flag register byte offset.
 */
#ifndef CNOR_PL011_FLAGS
#    define CNOR_PL011_FLAGS 0x18u
#endif

/**
 * @brief Integer baud divisor byte offset.
 */
#ifndef CNOR_PL011_INTEGER
#    define CNOR_PL011_INTEGER 0x24u
#endif

/**
 * @brief Fractional baud divisor byte offset.
 */
#ifndef CNOR_PL011_FRACTION
#    define CNOR_PL011_FRACTION 0x28u
#endif

/**
 * @brief Line control byte offset.
 */
#ifndef CNOR_PL011_LINE
#    define CNOR_PL011_LINE 0x2Cu
#endif

/**
 * @brief UART control byte offset.
 */
#ifndef CNOR_PL011_CONTROL
#    define CNOR_PL011_CONTROL 0x30u
#endif

/**
 * @brief Interrupt mask byte offset.
 */
#ifndef CNOR_PL011_MASK
#    define CNOR_PL011_MASK 0x38u
#endif

/**
 * @brief Interrupt clear byte offset.
 */
#ifndef CNOR_PL011_CLEAR
#    define CNOR_PL011_CLEAR 0x44u
#endif

/**
 * @brief All defined interrupt clear bits.
 */
#ifndef CNOR_PL011_CLEAR_ALL
#    define CNOR_PL011_CLEAR_ALL 0x7FFu
#endif

/**
 * @brief Transmit FIFO full flag.
 */
#ifndef CNOR_PL011_TX_FULL
#    define CNOR_PL011_TX_FULL (1u << 5)
#endif

/**
 * @brief Eight-bit word length and FIFO enable, no parity.
 */
#ifndef CNOR_PL011_LINE_8_FIFO
#    define CNOR_PL011_LINE_8_FIFO 0x70u
#endif

/**
 * @brief UART, transmit and receive enable bits.
 */
#ifndef CNOR_PL011_ENABLE
#    define CNOR_PL011_ENABLE 0x301u
#endif

/**
 * @brief Maximum transmit-ready polls per byte.
 */
#ifndef CNOR_PL011_POLL_LIMIT
#    define CNOR_PL011_POLL_LIMIT 1000000u
#endif

#endif
