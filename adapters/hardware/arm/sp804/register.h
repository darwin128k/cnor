/**
 * @file
 * @brief SP804 channel zero register offsets and control bits.
 */
#ifndef CNOR_ARM_SP804_REGISTER_H
#define CNOR_ARM_SP804_REGISTER_H

/**
 * @brief Initial and periodic reload value byte offset.
 */
#ifndef CNOR_SP804_LOAD
#    define CNOR_SP804_LOAD 0x00u
#endif

/**
 * @brief Timer control byte offset.
 */
#ifndef CNOR_SP804_CONTROL
#    define CNOR_SP804_CONTROL 0x08u
#endif

/**
 * @brief Interrupt clear byte offset.
 */
#ifndef CNOR_SP804_INTERRUPT_CLEAR
#    define CNOR_SP804_INTERRUPT_CLEAR 0x0Cu
#endif

/**
 * @brief Masked interrupt status byte offset.
 */
#ifndef CNOR_SP804_MASKED_STATUS
#    define CNOR_SP804_MASKED_STATUS 0x14u
#endif

/**
 * @brief Write value to clear interrupt status.
 */
#ifndef CNOR_SP804_CLEAR
#    define CNOR_SP804_CLEAR 1u
#endif

/**
 * @brief 32-bit counter mode.
 */
#ifndef CNOR_SP804_32_BIT
#    define CNOR_SP804_32_BIT (1u << 1)
#endif

/**
 * @brief Interrupt enable bit.
 */
#ifndef CNOR_SP804_IRQ_ENABLE
#    define CNOR_SP804_IRQ_ENABLE (1u << 5)
#endif

/**
 * @brief Periodic mode bit.
 */
#ifndef CNOR_SP804_PERIODIC
#    define CNOR_SP804_PERIODIC (1u << 6)
#endif

/**
 * @brief Timer enable bit.
 */
#ifndef CNOR_SP804_ENABLE
#    define CNOR_SP804_ENABLE (1u << 7)
#endif

#endif
