/**
 * @file
 * @brief First PL011 as the receiver of the common console probe.
 */
#ifndef CNOR_VERSATILE_CONSOLE_H
#define CNOR_VERSATILE_CONSOLE_H

#include "targets/qemu/console/serial.h"
#include "targets/arm/versatile/clock.h"
#include "adapters/hardware/arm/pl011/pl011.h"

/**
 * @brief Caller-owned serial receiver state.
 */
struct cnor_versatile_console
{
    /**
     * @brief Borrowed initialized UART.
     */
    const cnor_pl011_t *uart;
    /**
     * @brief Borrowed running clock, the owner of controller and dispatcher.
     */
    cnor_versatile_clock_t *clock;
    /**
     * @brief Destination while receiving, otherwise null.
     */
    const cnor_qemu_sink_t *sink;
};
/**
 * @brief Alias for the serial receiver state.
 */
typedef struct cnor_versatile_console cnor_versatile_console_t;

/**
 * @brief Describe the receiver to the common probe.
 * @param[in,out] console State live while the result is in use, with UART and clock set.
 * @return Borrowed operations over the state.
 */
cnor_qemu_serial_t
cnor_versatile_console_serial(cnor_versatile_console_t *console);

#endif /* CNOR_VERSATILE_CONSOLE_H */
