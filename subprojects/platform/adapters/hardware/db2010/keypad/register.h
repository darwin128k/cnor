/**
 * @file
 * @brief W810 modeled keypad register and matrix geometry.
 */
#ifndef CNOR_DB2010_KEYPAD_REGISTER_H
#define CNOR_DB2010_KEYPAD_REGISTER_H

/**
 * @brief Modeled 16-bit keypad register bank base.
 */
#ifndef CNOR_DB2010_KEYPAD_BASE
#    define CNOR_DB2010_KEYPAD_BASE 0xfb010000u

#endif /* CNOR_DB2010_KEYPAD_BASE */

/**
 * @brief Register bank byte extent.
 */
#ifndef CNOR_DB2010_KEYPAD_EXTENT
#    define CNOR_DB2010_KEYPAD_EXTENT 4u

#endif /* CNOR_DB2010_KEYPAD_EXTENT */

/**
 * @brief Scanner control byte offset.
 */
#ifndef CNOR_DB2010_KEYPAD_CONTROL
#    define CNOR_DB2010_KEYPAD_CONTROL 0u

#endif /* CNOR_DB2010_KEYPAD_CONTROL */

/**
 * @brief Row drive and column sense byte offset.
 */
#ifndef CNOR_DB2010_KEYPAD_MATRIX
#    define CNOR_DB2010_KEYPAD_MATRIX 2u

#endif /* CNOR_DB2010_KEYPAD_MATRIX */

/**
 * @brief W810 scanner enabled, IRQ disabled and pending acknowledged.
 */
#ifndef CNOR_DB2010_KEYPAD_ENABLE
#    define CNOR_DB2010_KEYPAD_ENABLE 0x1a4u

#endif /* CNOR_DB2010_KEYPAD_ENABLE */

/**
 * @brief Scanner and IRQ enabled; writing acknowledges the pending contact.
 */
#ifndef CNOR_DB2010_KEYPAD_IRQ_ACK
#    define CNOR_DB2010_KEYPAD_IRQ_ACK 0x3a4u

#endif /* CNOR_DB2010_KEYPAD_IRQ_ACK */

/**
 * @brief W810 scanner and IRQ disabled, pending acknowledged.
 */
#ifndef CNOR_DB2010_KEYPAD_DISABLE
#    define CNOR_DB2010_KEYPAD_DISABLE 0x124u

#endif /* CNOR_DB2010_KEYPAD_DISABLE */

/**
 * @brief All six row outputs high.
 */
#ifndef CNOR_DB2010_KEYPAD_ALL_ROWS
#    define CNOR_DB2010_KEYPAD_ALL_ROWS 0x3fu

#endif /* CNOR_DB2010_KEYPAD_ALL_ROWS */

/**
 * @brief Column sense starting bit in the matrix register.
 */
#ifndef CNOR_DB2010_KEYPAD_COLUMN_SHIFT
#    define CNOR_DB2010_KEYPAD_COLUMN_SHIFT 6u

#endif /* CNOR_DB2010_KEYPAD_COLUMN_SHIFT */

/**
 * @brief Number of rows containing currently normalized keys.
 */
#ifndef CNOR_DB2010_KEYPAD_ROW_COUNT
#    define CNOR_DB2010_KEYPAD_ROW_COUNT 5u

#endif /* CNOR_DB2010_KEYPAD_ROW_COUNT */

/**
 * @brief Number of physical column contacts.
 */
#ifndef CNOR_DB2010_KEYPAD_COLUMN_COUNT
#    define CNOR_DB2010_KEYPAD_COLUMN_COUNT 5u

#endif /* CNOR_DB2010_KEYPAD_COLUMN_COUNT */

/**
 * @brief Mask of the five used columns.
 */
#ifndef CNOR_DB2010_KEYPAD_COLUMN_MASK
#    define CNOR_DB2010_KEYPAD_COLUMN_MASK 0x1fu

#endif /* CNOR_DB2010_KEYPAD_COLUMN_MASK */

/**
 * @brief Column grounded independently of rows by the power key.
 */
#ifndef CNOR_DB2010_KEYPAD_POWER_COLUMN
#    define CNOR_DB2010_KEYPAD_POWER_COLUMN 1u

#endif /* CNOR_DB2010_KEYPAD_POWER_COLUMN */

/**
 * @brief Capacity for all supported key transitions in one scan.
 */
#ifndef CNOR_DB2010_KEYPAD_EVENT_CAPACITY
#    define CNOR_DB2010_KEYPAD_EVENT_CAPACITY 20u

#endif /* CNOR_DB2010_KEYPAD_EVENT_CAPACITY */

#endif /* CNOR_DB2010_KEYPAD_REGISTER_H */
