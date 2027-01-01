/**
 * @file
 * @brief Run a list of tests on a machine without an operating system.
 */
#ifndef CNOR_TEST_MACHINE_RUN_H
#define CNOR_TEST_MACHINE_RUN_H

#include "cnor/test/machine.h"

/**
 * @brief Run every case of this program and finish with the result.
 * @param[in] machine Borrowed complete board services.
 */
void
cnor_test_machine_run(const cnor_test_machine_t *machine);

#endif /* CNOR_TEST_MACHINE_RUN_H */
