/**
 * @file
 * @brief Run a list of tests on a machine without an operating system.
 */
#include "cnor/test/machine/run.h"
#include "cnor/test/list.h"
#include <lh/test/main.h>

/**
 * @brief Pass a part of the report to the console of the board.
 * @param[in] self Borrowed board services.
 * @param[in] buf Bytes to write.
 * @param[in] size Number of bytes.
 * @return Number of bytes written, zero on failure.
 */
static lh_ssize_t
write_report(lh_self_ptr self, const lh_ptr buf, lh_usize_t size)
{
    const cnor_test_machine_t *machine = self;
    return machine->console.write(machine->console.context, buf, size) ? (lh_ssize_t)size : 0;
}

void
cnor_test_machine_run(const cnor_test_machine_t *machine)
{
    /* If a case takes the machine down, its name is the last one in the output. */
    lh_char_t name[] = "cnor", option[] = "--trace";
    lh_char_t *arguments[] = {name, option, lh_null};
    lh_io_writer_t writer;
    lh_io_writer_init(&writer, write_report, (lh_ptr)machine);
    int status = lh_test_main(2, arguments, cnor_test_list, cnor_test_list_count, &writer);
    machine->finish(machine->context, status == LH_TEST_MAIN_PASSED);
}
