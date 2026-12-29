/**
 * @file
 * @brief DB2010 cascaded timer interrupt controller registers.
 */
#ifndef CNOR_DB2010_IRQ_REGISTER_H
#define CNOR_DB2010_IRQ_REGISTER_H
/**
 * @brief Primary interrupt mask; one masks a source.
 */
#ifndef CNOR_DB2010_IRQ_PRIMARY_MASK
#    define CNOR_DB2010_IRQ_PRIMARY_MASK 0xfb020104u
#endif

/**
 * @brief Secondary interrupt mask.
 */
#ifndef CNOR_DB2010_IRQ_SECONDARY_MASK
#    define CNOR_DB2010_IRQ_SECONDARY_MASK 0xfb020204u
#endif

/**
 * @brief Selected primary controller line.
 */
#ifndef CNOR_DB2010_IRQ_PRIMARY_SELECT
#    define CNOR_DB2010_IRQ_PRIMARY_SELECT 0xfb020110u
#endif

/**
 * @brief Selected secondary controller line.
 */
#ifndef CNOR_DB2010_IRQ_SECONDARY_SELECT
#    define CNOR_DB2010_IRQ_SECONDARY_SELECT 0xfb020210u
#endif

/**
 * @brief Primary controller acknowledgment register.
 */
#ifndef CNOR_DB2010_IRQ_PRIMARY_ACK
#    define CNOR_DB2010_IRQ_PRIMARY_ACK 0xfb020118u
#endif

/**
 * @brief Secondary controller acknowledgment register.
 */
#ifndef CNOR_DB2010_IRQ_SECONDARY_ACK
#    define CNOR_DB2010_IRQ_SECONDARY_ACK 0xfb020218u
#endif

/**
 * @brief Primary line for the secondary controller.
 */
#ifndef CNOR_DB2010_IRQ_CASCADE
#    define CNOR_DB2010_IRQ_CASCADE 28u
#endif

/**
 * @brief Secondary TIMER1 line.
 */
#ifndef CNOR_DB2010_IRQ_TIMER_LINE
#    define CNOR_DB2010_IRQ_TIMER_LINE 25u
#endif

/**
 * @brief Value to acknowledge a selected controller.
 */
#ifndef CNOR_DB2010_IRQ_ACK
#    define CNOR_DB2010_IRQ_ACK 1u
#endif
#endif
