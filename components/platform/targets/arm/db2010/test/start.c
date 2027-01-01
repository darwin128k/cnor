/**
 * @file
 * @brief Run tests on the DB2010 model: report and result through semihosting.
 *
 * The board has no known debug output that works without firmware.
 */
#include "targets/arm/db2010/start.h"
#include "targets/arm/test/fault.h"
#include "targets/qemu/arm/semihost/console.h"
#include "targets/qemu/arm/semihost/command.h"
#include "targets/qemu/arm/semihost/finish.h"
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
 * @brief Services of this board.
 */
static cnor_test_machine_t machine = {
    {cnor_arm_semihost_console_write, lh_null}, cnor_arm_semihost_finish, lh_null, lh_null};

void
cnor_arm_test_fault(void)
{
    cnor_test_machine_fault(&machine);
}

void
cnor_db2010_entry(void)
{
    if (!cnor_arm_semihost_command(command, sizeof(command)))
    {
        machine.finish(machine.context, lh_bool_false);
        return;
    }
    machine.name = cnor_test_machine_name(command);
    cnor_test_machine_run(&machine);
}
