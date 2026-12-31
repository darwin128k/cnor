/**
 * @file
 * @brief Device-independent test application grant IDs and requested rectangle.
 */
#ifndef CNOR_QEMU_PROGRAM_SERVICES_LAYOUT_H
#define CNOR_QEMU_PROGRAM_SERVICES_LAYOUT_H

/**
 * @brief Grant for the normalized input operation.
 */
#ifndef CNOR_QEMU_SERVICE_INPUT
#    define CNOR_QEMU_SERVICE_INPUT 1u

#endif /* CNOR_QEMU_SERVICE_INPUT */
/**
 * @brief Grant for bounded RGB565 fill.
 */
#ifndef CNOR_QEMU_SERVICE_DISPLAY
#    define CNOR_QEMU_SERVICE_DISPLAY 2u

#endif /* CNOR_QEMU_SERVICE_DISPLAY */
/**
 * @brief Deliberately unauthorized grant.
 */
#ifndef CNOR_QEMU_SERVICE_DENIED
#    define CNOR_QEMU_SERVICE_DENIED 3u

#endif /* CNOR_QEMU_SERVICE_DENIED */
/**
 * @brief Rectangle origin x coordinate.
 */
#ifndef CNOR_QEMU_SERVICE_X
#    define CNOR_QEMU_SERVICE_X 72u

#endif /* CNOR_QEMU_SERVICE_X */
/**
 * @brief Rectangle origin y coordinate.
 */
#ifndef CNOR_QEMU_SERVICE_Y
#    define CNOR_QEMU_SERVICE_Y 98u

#endif /* CNOR_QEMU_SERVICE_Y */
/**
 * @brief Rectangle width in pixels.
 */
#ifndef CNOR_QEMU_SERVICE_WIDTH
#    define CNOR_QEMU_SERVICE_WIDTH 32u

#endif /* CNOR_QEMU_SERVICE_WIDTH */
/**
 * @brief Rectangle height in pixels.
 */
#ifndef CNOR_QEMU_SERVICE_HEIGHT
#    define CNOR_QEMU_SERVICE_HEIGHT 24u

#endif /* CNOR_QEMU_SERVICE_HEIGHT */
/**
 * @brief Magenta RGB565 color chosen by the user program.
 */
#ifndef CNOR_QEMU_SERVICE_COLOR
#    define CNOR_QEMU_SERVICE_COLOR 0xf81fu

#endif /* CNOR_QEMU_SERVICE_COLOR */

#endif /* CNOR_QEMU_PROGRAM_SERVICES_LAYOUT_H */
