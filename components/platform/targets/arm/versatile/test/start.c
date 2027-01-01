/**
 * @file
 * @brief Run tests on ARM Versatile in QEMU: report to PL011, result through semihosting.
 */
#include "targets/arm/versatile/start.h"
#include "targets/arm/versatile/layout.h"
#include "targets/arm/versatile/test/fault.h"
#include "targets/qemu/arm/semihost.h"
#include "adapters/hardware/arm/pl011/pl011.h"
#include "cnor/test/machine.h"
#include "lh/core/null.h"

/**
 * @brief Line that explains a run without a summary.
 */
#ifndef CNOR_VERSATILE_TEST_FAULT_MESSAGE
#    define CNOR_VERSATILE_TEST_FAULT_MESSAGE "\nCNOR: the last case raised an exception\n"
#endif /* CNOR_VERSATILE_TEST_FAULT_MESSAGE */

/**
 * @brief End QEMU with the result.
 * @param[in] context Unused.
 * @param[in] passed Result of the run.
 */
static void
finish(void *context, lh_bool_t passed)
{
    (void)context;
    cnor_arm_semihost_exit(passed ? 0u : 1u);
}

void
cnor_arm_versatile_test_fault(void)
{
    cnor_pl011_t uart = {CNOR_VERSATILE_UART_BASE};
    (void)cnor_pl011_write(&uart, CNOR_VERSATILE_TEST_FAULT_MESSAGE,
                           sizeof(CNOR_VERSATILE_TEST_FAULT_MESSAGE) - 1u);
    finish(lh_null, lh_bool_false);
}

void
cnor_arm_versatile_entry(void)
{
    cnor_pl011_t uart = {CNOR_VERSATILE_UART_BASE};
    cnor_pl011_init(&uart, CNOR_VERSATILE_UART_INTEGER, CNOR_VERSATILE_UART_FRACTION);
    cnor_test_machine_t machine = {{cnor_pl011_write, &uart}, finish, lh_null};
    cnor_test_machine_run(&machine);
}
