/**
 * @file
 * @brief First serial port as the receiver of the common console probe.
 */
#ifndef CNOR_QEMU_X86_CONSOLE_H
#define CNOR_QEMU_X86_CONSOLE_H

#include "targets/qemu/console/serial.h"
#include "targets/x86/multiboot/clock.h"
#include "adapters/hardware/x86/uart.h"

/**
 * @brief Caller-owned serial receiver state.
 */
struct cnor_qemu_x86_console
{
    /**
     * @brief Borrowed initialized UART.
     */
    const cnor_x86_uart_t *uart;
    /**
     * @brief Borrowed running clock, the owner of the interrupt dispatcher.
     */
    cnor_qemu_clock_t *clock;
    /**
     * @brief Destination while receiving, otherwise null.
     */
    const cnor_qemu_sink_t *sink;
};
/**
 * @brief Alias for the serial receiver state.
 */
typedef struct cnor_qemu_x86_console cnor_qemu_x86_console_t;

/**
 * @brief Describe the receiver to the common probe.
 * @param[in,out] console State live while the result is in use, with UART and clock set.
 * @return Borrowed operations over the state.
 */
cnor_qemu_serial_t
cnor_qemu_x86_console_serial(cnor_qemu_x86_console_t *console);

#endif /* CNOR_QEMU_X86_CONSOLE_H */
