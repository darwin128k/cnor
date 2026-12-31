/**
 * @file
 * @brief PL190 controller register offsets.
 */
#ifndef CNOR_ARM_PL190_REGISTER_H
#define CNOR_ARM_PL190_REGISTER_H

/**
 * @brief IRQ status byte offset.
 */
#ifndef CNOR_PL190_IRQ_STATUS
#    define CNOR_PL190_IRQ_STATUS 0x00u

#endif /* CNOR_PL190_IRQ_STATUS */

/**
 * @brief IRQ/FIQ selection byte offset.
 */
#ifndef CNOR_PL190_SELECT
#    define CNOR_PL190_SELECT 0x0Cu

#endif /* CNOR_PL190_SELECT */

/**
 * @brief Interrupt enable set byte offset.
 */
#ifndef CNOR_PL190_ENABLE
#    define CNOR_PL190_ENABLE 0x10u

#endif /* CNOR_PL190_ENABLE */

/**
 * @brief Interrupt enable clear byte offset.
 */
#ifndef CNOR_PL190_CLEAR
#    define CNOR_PL190_CLEAR 0x14u

#endif /* CNOR_PL190_CLEAR */

/**
 * @brief Active vector address and completion byte offset.
 */
#ifndef CNOR_PL190_VECTOR
#    define CNOR_PL190_VECTOR 0x30u

#endif /* CNOR_PL190_VECTOR */

/**
 * @brief Number of interrupt sources.
 */
#ifndef CNOR_PL190_SOURCES
#    define CNOR_PL190_SOURCES 32u

#endif /* CNOR_PL190_SOURCES */

#endif /* CNOR_ARM_PL190_REGISTER_H */
