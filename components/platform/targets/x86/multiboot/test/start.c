/**
 * @file
 * @brief Run tests on the QEMU PC: report to the serial port, result to the exit device.
 */
#include "targets/x86/multiboot/start.h"
#include "targets/x86/multiboot/layout.h"
#include "adapters/boot/multiboot/command.h"
#include "adapters/boot/multiboot/layout.h"
#include "adapters/hardware/x86/port.h"
#include "adapters/hardware/x86/uart.h"
#include "cnor/test/machine/name.h"
#include "cnor/test/machine/run.h"
#include "lh/core/addr.h"
#include "lh/core/null.h"

/**
 * @brief End QEMU with the result.
 * @param[in] context Unused.
 * @param[in] passed Result of the run.
 */
static void
finish(void *context, lh_bool_t passed)
{
    (void)context;
    cnor_x86_port_write32(CNOR_QEMU_EXIT_PORT,
                          passed ? CNOR_QEMU_EXIT_SUCCESS : CNOR_QEMU_EXIT_FAILURE);
}

void
cnor_qemu_entry(lh_u32_t magic, lh_u32_t information)
{
    cnor_x86_uart_t uart = {CNOR_QEMU_UART_PORT};
    cnor_x86_uart_init(&uart);
    cnor_test_machine_t machine = {{cnor_x86_uart_write, &uart}, finish, lh_null, lh_null};
    if (magic == CNOR_MULTIBOOT_LOADER_MAGIC)
    {
        lh_u32_t line = cnor_multiboot_command((const lh_u8_t *)(lh_uaddr_t)information);
        machine.name = cnor_test_machine_name((const char *)(lh_uaddr_t)line);
    }
    cnor_test_machine_run(&machine);
}
