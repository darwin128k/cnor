/**
 * @file
 * @brief What a machine without an operating system gives to a test program.
 *
 * A board starts, fills this structure and gives it to cnor_test_machine_run().
 * Everything else, the list, the checks and the report, is the same as on a host.
 */
#ifndef CNOR_TEST_MACHINE_H
#define CNOR_TEST_MACHINE_H

#include "cnor/console/writer.h"
#include "cnor/test/machine/finish.h"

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
    /**
     * @brief Name or pattern of the cases to run, `--list` to write all names, or null for all.
     */
    const char *name;
};
/**
 * @brief Alias for the services of a board that runs tests.
 */
typedef struct cnor_test_machine cnor_test_machine_t;

#endif /* CNOR_TEST_MACHINE_H */
