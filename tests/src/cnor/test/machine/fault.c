/**
 * @file
 * @brief End of a run that an unexpected exception stopped.
 */
#include "cnor/test/machine/fault.h"

/**
 * @brief Line that explains a run without a summary.
 */
#ifndef CNOR_TEST_MACHINE_FAULT_MESSAGE
#    define CNOR_TEST_MACHINE_FAULT_MESSAGE "\nCNOR: the last case raised an exception\n"
#endif /* CNOR_TEST_MACHINE_FAULT_MESSAGE */

void
cnor_test_machine_fault(const cnor_test_machine_t *machine)
{
    (void)machine->console.write(machine->console.context, CNOR_TEST_MACHINE_FAULT_MESSAGE,
                                 sizeof(CNOR_TEST_MACHINE_FAULT_MESSAGE) - 1u);
    machine->finish(machine->context, lh_bool_false);
}
