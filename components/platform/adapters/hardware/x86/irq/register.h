/**
 * @file
 * @brief Constants of the legacy PC interrupt and timer controllers.
 */
#ifndef CNOR_X86_IRQ_REGISTER_H
#define CNOR_X86_IRQ_REGISTER_H

/**
 * @brief Master 8259 command port.
 */
#ifndef CNOR_X86_PIC_MASTER_COMMAND
#    define CNOR_X86_PIC_MASTER_COMMAND 0x20u
#endif /* CNOR_X86_PIC_MASTER_COMMAND */

/**
 * @brief Master 8259 data port.
 */
#ifndef CNOR_X86_PIC_MASTER_DATA
#    define CNOR_X86_PIC_MASTER_DATA 0x21u
#endif /* CNOR_X86_PIC_MASTER_DATA */

/**
 * @brief Slave 8259 command port.
 */
#ifndef CNOR_X86_PIC_SLAVE_COMMAND
#    define CNOR_X86_PIC_SLAVE_COMMAND 0xA0u
#endif /* CNOR_X86_PIC_SLAVE_COMMAND */

/**
 * @brief Slave 8259 data port.
 */
#ifndef CNOR_X86_PIC_SLAVE_DATA
#    define CNOR_X86_PIC_SLAVE_DATA 0xA1u
#endif /* CNOR_X86_PIC_SLAVE_DATA */

/**
 * @brief Initialize cascaded PIC with ICW4.
 */
#ifndef CNOR_X86_PIC_ICW1
#    define CNOR_X86_PIC_ICW1 0x11u
#endif /* CNOR_X86_PIC_ICW1 */

/**
 * @brief Master interrupt vector base.
 */
#ifndef CNOR_X86_PIC_MASTER_VECTOR
#    define CNOR_X86_PIC_MASTER_VECTOR 32u
#endif /* CNOR_X86_PIC_MASTER_VECTOR */

/**
 * @brief Slave interrupt vector base.
 */
#ifndef CNOR_X86_PIC_SLAVE_VECTOR
#    define CNOR_X86_PIC_SLAVE_VECTOR 40u
#endif /* CNOR_X86_PIC_SLAVE_VECTOR */

/**
 * @brief Slave connected to master IRQ2.
 */
#ifndef CNOR_X86_PIC_MASTER_CASCADE
#    define CNOR_X86_PIC_MASTER_CASCADE 0x04u
#endif /* CNOR_X86_PIC_MASTER_CASCADE */

/**
 * @brief Slave identity on IRQ2.
 */
#ifndef CNOR_X86_PIC_SLAVE_CASCADE
#    define CNOR_X86_PIC_SLAVE_CASCADE 0x02u
#endif /* CNOR_X86_PIC_SLAVE_CASCADE */

/**
 * @brief 8086 mode.
 */
#ifndef CNOR_X86_PIC_ICW4
#    define CNOR_X86_PIC_ICW4 0x01u
#endif /* CNOR_X86_PIC_ICW4 */

/**
 * @brief Mask all eight local interrupt sources.
 */
#ifndef CNOR_X86_PIC_MASK_ALL
#    define CNOR_X86_PIC_MASK_ALL 0xFFu
#endif /* CNOR_X86_PIC_MASK_ALL */

/**
 * @brief Non-specific end of interrupt command.
 */
#ifndef CNOR_X86_PIC_EOI
#    define CNOR_X86_PIC_EOI 0x20u
#endif /* CNOR_X86_PIC_EOI */

/**
 * @brief PIT channel zero data port.
 */
#ifndef CNOR_X86_PIT_PORT
#    define CNOR_X86_PIT_PORT 0x40u
#endif /* CNOR_X86_PIT_PORT */

/**
 * @brief PIT mode control port.
 */
#ifndef CNOR_X86_PIT_CONTROL
#    define CNOR_X86_PIT_CONTROL 0x43u
#endif /* CNOR_X86_PIT_CONTROL */

/**
 * @brief Channel zero, low/high divisor, rate generator.
 */
#ifndef CNOR_X86_PIT_RATE_MODE
#    define CNOR_X86_PIT_RATE_MODE 0x34u
#endif /* CNOR_X86_PIT_RATE_MODE */

/**
 * @brief Nominal PIT input clock in hertz.
 */
#ifndef CNOR_X86_PIT_INPUT_HZ
#    define CNOR_X86_PIT_INPUT_HZ 1193182u
#endif /* CNOR_X86_PIT_INPUT_HZ */

/**
 * @brief Minimum valid mode-2 divisor.
 */
#ifndef CNOR_X86_PIT_DIVISOR_MIN
#    define CNOR_X86_PIT_DIVISOR_MIN 2u
#endif /* CNOR_X86_PIT_DIVISOR_MIN */

/**
 * @brief Largest directly represented nonzero divisor.
 */
#ifndef CNOR_X86_PIT_DIVISOR_MAX
#    define CNOR_X86_PIT_DIVISOR_MAX 65535u
#endif /* CNOR_X86_PIT_DIVISOR_MAX */

/**
 * @brief Controller-local timer interrupt source.
 */
#ifndef CNOR_X86_PIT_IRQ
#    define CNOR_X86_PIT_IRQ 0u
#endif /* CNOR_X86_PIT_IRQ */

/**
 * @brief Controller-local source of the first serial port.
 */
#ifndef CNOR_X86_SERIAL_IRQ
#    define CNOR_X86_SERIAL_IRQ 4u
#endif /* CNOR_X86_SERIAL_IRQ */

/**
 * @brief Number of sources of the master controller.
 */
#ifndef CNOR_X86_PIC_SOURCES
#    define CNOR_X86_PIC_SOURCES 8u
#endif /* CNOR_X86_PIC_SOURCES */

/**
 * @brief Mask bit for master IRQ0.
 */
#ifndef CNOR_X86_PIT_IRQ_MASK
#    define CNOR_X86_PIT_IRQ_MASK 0x01u
#endif /* CNOR_X86_PIT_IRQ_MASK */

/**
 * @brief Width of the low/high divisor byte.
 */
#ifndef CNOR_X86_PIT_DIVISOR_BYTE_BITS
#    define CNOR_X86_PIT_DIVISOR_BYTE_BITS 8u
#endif /* CNOR_X86_PIT_DIVISOR_BYTE_BITS */

#endif /* CNOR_X86_IRQ_REGISTER_H */
