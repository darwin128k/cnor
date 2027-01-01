/**
 * @file
 * @brief End of a run that an unexpected exception stopped.
 */
#ifndef CNOR_TEST_MACHINE_FAULT_H
#define CNOR_TEST_MACHINE_FAULT_H

#include "cnor/test/machine.h"

/**
 * @brief Explain in the report that there is no summary, and finish as failed.
 *
 * A board that can catch exceptions calls it from its handler.
 * @param[in] machine Borrowed complete board services.
 */
void
cnor_test_machine_fault(const cnor_test_machine_t *machine);

#endif /* CNOR_TEST_MACHINE_FAULT_H */
