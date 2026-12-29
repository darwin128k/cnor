/**
 * @file
 * @brief QEMU PC smoke-test configuration, not portable kernel constants.
 */
#ifndef CNOR_QEMU_LAYOUT_H
#define CNOR_QEMU_LAYOUT_H

/**
 * @brief PC COM1 I/O address.
 */
#ifndef CNOR_QEMU_UART_PORT
#    define CNOR_QEMU_UART_PORT 0x3F8u
#endif

/**
 * @brief QEMU isa-debug-exit device I/O address.
 */
#ifndef CNOR_QEMU_EXIT_PORT
#    define CNOR_QEMU_EXIT_PORT 0xF4u
#endif

/**
 * @brief Success value written to the QEMU exit device.
 */
#ifndef CNOR_QEMU_EXIT_SUCCESS
#    define CNOR_QEMU_EXIT_SUCCESS 0x10u
#endif

/**
 * @brief Failure value written to the QEMU exit device.
 */
#ifndef CNOR_QEMU_EXIT_FAILURE
#    define CNOR_QEMU_EXIT_FAILURE 0x11u
#endif

/**
 * @brief Maximum normalized memory regions in the smoke test.
 */
#ifndef CNOR_QEMU_MEMORY_CAPACITY
#    define CNOR_QEMU_MEMORY_CAPACITY 64u
#endif

/**
 * @brief Identifier of the optional diagnostic module.
 */
#ifndef CNOR_QEMU_REPORT_MODULE
#    define CNOR_QEMU_REPORT_MODULE 1u
#endif
/**
 * @brief Output emitted only by successful kernel module initialization.
 */
#ifndef CNOR_QEMU_ENTRY_MESSAGE
#    define CNOR_QEMU_ENTRY_MESSAGE "CNOR: kernel entry OK\n"
#endif

/**
 * @brief Module identifier for the optional timer experiment.
 */
#ifndef CNOR_QEMU_CLOCK_MODULE
#    define CNOR_QEMU_CLOCK_MODULE 2u
#endif

/**
 * @brief Requested demonstration timer frequency in hertz.
 */
#ifndef CNOR_QEMU_CLOCK_HZ
#    define CNOR_QEMU_CLOCK_HZ 100u
#endif

/**
 * @brief Number of real delivered notifications required for success.
 */
#ifndef CNOR_QEMU_CLOCK_TICKS
#    define CNOR_QEMU_CLOCK_TICKS 3u
#endif

/**
 * @brief Output emitted only after the hardware timer experiment succeeds.
 */
#ifndef CNOR_QEMU_CLOCK_MESSAGE
#    define CNOR_QEMU_CLOCK_MESSAGE "CNOR: timer IRQ OK\n"
#endif

#endif
