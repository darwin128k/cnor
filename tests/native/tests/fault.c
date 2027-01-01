/**
 * @file
 * @brief Tests of the end of a run that an exception stopped.
 */
#include "cnor/test/machine/fault.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include "lh/core/null.h"

/**
 * @brief What a machine was told.
 */
struct record
{
    /**
     * @brief Bytes written before the end.
     */
    lh_usize_t bytes;
    /**
     * @brief Number of ends.
     */
    lh_usize_t ends;
    /**
     * @brief Result of the last end.
     */
    lh_bool_t passed;
    /**
     * @brief Result of every write.
     */
    lh_bool_t writable;
};

/**
 * @brief Count bytes of the report.
 * @param[in,out] context Record.
 * @param[in] data Unused bytes.
 * @param[in] bytes Number of bytes.
 * @return The prepared result.
 */
static lh_bool_t
write_record(void *context, const char *data, lh_usize_t bytes)
{
    struct record *record = context;
    (void)data;
    if (!record->ends)
    {
        record->bytes += bytes;
    }
    return record->writable;
}

/**
 * @brief Record the end.
 * @param[in,out] context Record.
 * @param[in] passed Result of the run.
 */
static void
finish_record(void *context, lh_bool_t passed)
{
    struct record *record = context;
    ++record->ends;
    record->passed = passed;
}

/**
 * @brief The message precedes one failed end.
 * @param[in,out] test Running test.
 */
static void
test_report(lh_test_t *test)
{
    struct record record = {0, 0, lh_bool_true, lh_bool_true};
    cnor_test_machine_t machine = {{write_record, &record}, finish_record, &record, lh_null};
    cnor_test_machine_fault(&machine);
    lh_test_check(test, record.bytes > 0);
    lh_test_check_eq(test, record.ends, 1);
    lh_test_check(test, !record.passed);
}

/**
 * @brief A broken output does not keep the machine from ending.
 * @param[in,out] test Running test.
 */
static void
test_broken_output(lh_test_t *test)
{
    struct record record = {0, 0, lh_bool_true, lh_bool_false};
    cnor_test_machine_t machine = {{write_record, &record}, finish_record, &record, lh_null};
    cnor_test_machine_fault(&machine);
    lh_test_check_eq(test, record.ends, 1);
    lh_test_check(test, !record.passed);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("test.fault", "report", test_report),
    lh_test_entry_initializer("test.fault", "broken_output", test_broken_output),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
