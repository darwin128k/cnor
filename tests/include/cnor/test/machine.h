/**
 * @file
 * @brief What a machine without an operating system gives to a test program.
 *
 * A board starts, fills this structure and calls cnor_test_machine_run().
 * Everything else, the list, the checks and the report, is the same as on a host.
 */
#ifndef CNOR_TEST_MACHINE_H
#define CNOR_TEST_MACHINE_H

#include "cnor/console/writer.h"
#include "lh/core/bool.h"

/**
 * @brief Tell the outside world the result and end the machine.
 *
 * It may return on a board that cannot be switched off.
 * @param[in,out] context Board state.
 * @param[in] passed Whether at least one case ran and none failed.
 */
typedef void (*cnor_test_machine_finish_fn_t)(void *context, lh_bool_t passed);

/**
 * @brief Services of a board that runs tests.
 */
struct cnor_test_machine
{
    /**
     * @brief Required destination of the report.
     */
    cnor_console_writer_t console;
    /**
     * @brief Required end of the run.
     */
    cnor_test_machine_finish_fn_t finish;
    /**
     * @brief Board state for the end of the run, or null.
     */
    void *context;
};
/**
 * @brief Alias for the services of a board that runs tests.
 */
typedef struct cnor_test_machine cnor_test_machine_t;

/**
 * @brief Run every case of this program and finish with the result.
 * @param[in] machine Borrowed complete board services.
 */
void
cnor_test_machine_run(const cnor_test_machine_t *machine);

#endif /* CNOR_TEST_MACHINE_H */
