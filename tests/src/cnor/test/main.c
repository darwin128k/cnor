/**
 * @file
 * @brief Shared entry point of the hosted test programs.
 *
 * LH owns the list, the checks, the report and the command line.
 * This file only gives them the standard output of the host.
 */
#include "cnor/test/list.h"
#include <lh/test/main.h>
#include <stdio.h>

/**
 * @brief Write a part of the report to the standard output.
 * @param[in] self Unused context.
 * @param[in] buf Bytes to write.
 * @param[in] size Number of bytes.
 * @return Number of bytes written.
 */
static lh_ssize_t
write_report(lh_self_ptr self, const lh_ptr buf, lh_usize_t size)
{
    size_t written = fwrite(buf, 1, size, stdout);
    (void)self;
    /* A case may end the process. The report has to be out before that. */
    fflush(stdout);
    return (lh_ssize_t)written;
}

/**
 * @brief Run the cases that the command line selects.
 * @param[in] argc Argument count.
 * @param[in] argv `--list`, or optionally `--trace` and a name or pattern.
 * @return Zero for success, one for a failed case or an unknown name, two for wrong usage.
 */
int
main(int argc, char **argv)
{
    lh_io_writer_t writer;
    lh_io_writer_init(&writer, write_report, NULL);
    return lh_test_main(argc, argv, cnor_test_list, cnor_test_list_count, &writer);
}
