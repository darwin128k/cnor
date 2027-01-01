/**
 * @file
 * @brief Run a list of tests on a machine without an operating system.
 */
#include "cnor/test/machine/run.h"
#include "cnor/test/list.h"
#include <lh/test/main.h>
#include <lh/test/report/text.h>
#include <lh/test/run.h>
#include <lh/test/summary.h>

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
    lh_io_writer_t writer;
    lh_io_writer_init(&writer, write_report, (lh_ptr)machine);
    if (machine->name && lh_test_main_is_option(machine->name, "--list"))
    {
        lh_test_main_list(cnor_test_list, cnor_test_list_count, &writer);
        machine->finish(machine->context, lh_bool_true);
        return;
    }
    /* If a case takes the machine down, its name is the last one in the output. */
    lh_test_report_t report;
    lh_test_report_text_init(&report, &writer, lh_bool_true);
    const lh_test_summary_t summary =
        lh_test_run(cnor_test_list, cnor_test_list_count, machine->name, &report);
    machine->finish(machine->context, lh_test_summary_is_success(&summary));
}
