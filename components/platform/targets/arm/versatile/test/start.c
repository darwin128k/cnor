/**
 * @file
 * @brief Run tests on ARM Versatile in QEMU: report to PL011, result through semihosting.
 */
#include "targets/arm/versatile/start.h"
#include "targets/arm/versatile/layout.h"
#include "targets/arm/test/fault.h"
#include "targets/qemu/arm/semihost/command.h"
#include "targets/qemu/arm/semihost/finish.h"
#include "adapters/hardware/arm/pl011/pl011.h"
#include "cnor/test/machine/fault.h"
#include "cnor/test/machine/name.h"
#include "cnor/test/machine/run.h"
#include "lh/core/null.h"

/**
 * @brief Room for the command line, which only names a test.
 */
#ifndef CNOR_TEST_COMMAND_BYTES
#    define CNOR_TEST_COMMAND_BYTES 256u
#endif /* CNOR_TEST_COMMAND_BYTES */

/**
 * @brief Command line of this run.
 */
static char command[CNOR_TEST_COMMAND_BYTES];

/**
 * @brief Serial port that takes the report.
 */
static cnor_pl011_t uart = {CNOR_VERSATILE_UART_BASE};

/**
 * @brief Services of this board.
 */
static cnor_test_machine_t machine = {
    {cnor_pl011_write, &uart}, cnor_arm_semihost_finish, lh_null, lh_null};

void
cnor_arm_test_fault(void)
{
    cnor_test_machine_fault(&machine);
}

void
cnor_arm_versatile_entry(void)
{
    cnor_pl011_init(&uart, CNOR_VERSATILE_UART_INTEGER, CNOR_VERSATILE_UART_FRACTION);
    if (!cnor_arm_semihost_command(command, sizeof(command)))
    {
        machine.finish(machine.context, lh_bool_false);
        return;
    }
    machine.name = cnor_test_machine_name(command);
    cnor_test_machine_run(&machine);
}
