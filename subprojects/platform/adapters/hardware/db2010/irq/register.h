/**
 * @file
 * @brief DB2010 primary and cascaded interrupt controller registers.
 */
#ifndef CNOR_DB2010_IRQ_REGISTER_H
#define CNOR_DB2010_IRQ_REGISTER_H

/**
 * @brief Primary interrupt mask; one masks a source.
 */
#ifndef CNOR_DB2010_IRQ_PRIMARY_MASK
#    define CNOR_DB2010_IRQ_PRIMARY_MASK 0xfb020104u

#endif /* CNOR_DB2010_IRQ_PRIMARY_MASK */

/**
 * @brief Secondary interrupt mask.
 */
#ifndef CNOR_DB2010_IRQ_SECONDARY_MASK
#    define CNOR_DB2010_IRQ_SECONDARY_MASK 0xfb020204u

#endif /* CNOR_DB2010_IRQ_SECONDARY_MASK */

/**
 * @brief Selected primary controller line.
 */
#ifndef CNOR_DB2010_IRQ_PRIMARY_SELECT
#    define CNOR_DB2010_IRQ_PRIMARY_SELECT 0xfb020110u

#endif /* CNOR_DB2010_IRQ_PRIMARY_SELECT */

/**
 * @brief Selected secondary controller line.
 */
#ifndef CNOR_DB2010_IRQ_SECONDARY_SELECT
#    define CNOR_DB2010_IRQ_SECONDARY_SELECT 0xfb020210u

#endif /* CNOR_DB2010_IRQ_SECONDARY_SELECT */

/**
 * @brief Primary controller acknowledgment register.
 */
#ifndef CNOR_DB2010_IRQ_PRIMARY_ACK
#    define CNOR_DB2010_IRQ_PRIMARY_ACK 0xfb020118u

#endif /* CNOR_DB2010_IRQ_PRIMARY_ACK */

/**
 * @brief Secondary controller acknowledgment register.
 */
#ifndef CNOR_DB2010_IRQ_SECONDARY_ACK
#    define CNOR_DB2010_IRQ_SECONDARY_ACK 0xfb020218u

#endif /* CNOR_DB2010_IRQ_SECONDARY_ACK */

/**
 * @brief Primary line for the secondary controller.
 */
#ifndef CNOR_DB2010_IRQ_CASCADE
#    define CNOR_DB2010_IRQ_CASCADE 28u

#endif /* CNOR_DB2010_IRQ_CASCADE */

/**
 * @brief Secondary TIMER1 line.
 */
#ifndef CNOR_DB2010_IRQ_TIMER_LINE
#    define CNOR_DB2010_IRQ_TIMER_LINE 25u

#endif /* CNOR_DB2010_IRQ_TIMER_LINE */

/**
 * @brief Value to acknowledge a selected controller.
 */
#ifndef CNOR_DB2010_IRQ_ACK
#    define CNOR_DB2010_IRQ_ACK 1u

#endif /* CNOR_DB2010_IRQ_ACK */

/**
 * @brief Tertiary interrupt mask, one masks a source.
 */
#ifndef CNOR_DB2010_IRQ_TERTIARY_MASK
#    define CNOR_DB2010_IRQ_TERTIARY_MASK 0xfb020304u

#endif /* CNOR_DB2010_IRQ_TERTIARY_MASK */

/**
 * @brief Selected tertiary controller line.
 */
#ifndef CNOR_DB2010_IRQ_TERTIARY_SELECT
#    define CNOR_DB2010_IRQ_TERTIARY_SELECT 0xfb020310u

#endif /* CNOR_DB2010_IRQ_TERTIARY_SELECT */

/**
 * @brief Tertiary controller acknowledgment register.
 */
#ifndef CNOR_DB2010_IRQ_TERTIARY_ACK
#    define CNOR_DB2010_IRQ_TERTIARY_ACK 0xfb020318u

#endif /* CNOR_DB2010_IRQ_TERTIARY_ACK */

/**
 * @brief Primary line for the tertiary controller.
 */
#ifndef CNOR_DB2010_IRQ_TERTIARY_CASCADE
#    define CNOR_DB2010_IRQ_TERTIARY_CASCADE 30u

#endif /* CNOR_DB2010_IRQ_TERTIARY_CASCADE */

/**
 * @brief Tertiary keypad line.
 */
#ifndef CNOR_DB2010_IRQ_KEYPAD_LINE
#    define CNOR_DB2010_IRQ_KEYPAD_LINE 0u

#endif /* CNOR_DB2010_IRQ_KEYPAD_LINE */

/**
 * @brief Board-assigned tertiary interrupt resource domain.
 */
#ifndef CNOR_DB2010_IRQ_TERTIARY_DOMAIN
#    define CNOR_DB2010_IRQ_TERTIARY_DOMAIN 3u

#endif /* CNOR_DB2010_IRQ_TERTIARY_DOMAIN */

#endif /* CNOR_DB2010_IRQ_REGISTER_H */
