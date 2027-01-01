/**
 * @file
 * @brief Run tests on the DB2010 model: report and result through semihosting.
 *
 * The board has no known debug output that works without firmware.
 */
#include "targets/arm/db2010/start.h"
#include "targets/arm/test/fault.h"
#include "targets/qemu/arm/semihost.h"
#include "cnor/test/machine.h"
#include "lh/core/null.h"
#include "lh/core/size.h"

/**
 * @brief Bytes of the report passed to the emulator at once.
 */
#ifndef CNOR_DB2010_TEST_CHUNK_BYTES
#    define CNOR_DB2010_TEST_CHUNK_BYTES 128u
#endif /* CNOR_DB2010_TEST_CHUNK_BYTES */

/**
 * @brief Line that explains a run without a summary.
 */
#ifndef CNOR_DB2010_TEST_FAULT_MESSAGE
#    define CNOR_DB2010_TEST_FAULT_MESSAGE "\nCNOR: the last case raised an exception\n"
#endif /* CNOR_DB2010_TEST_FAULT_MESSAGE */

/**
 * @brief Write text of a known length through an output that expects a final zero byte.
 * @param[in] context Unused.
 * @param[in] text Borrowed text without zero bytes.
 * @param[in] bytes Length of the text.
 * @return Always true, the emulator reports no failure.
 */
static lh_bool_t
write_text(void *context, const char *text, lh_usize_t bytes)
{
    char chunk[CNOR_DB2010_TEST_CHUNK_BYTES + 1u];
    lh_usize_t used = 0;
    (void)context;
    for (lh_usize_t i = 0; i < bytes; ++i)
    {
        chunk[used++] = text[i];
        if (used == CNOR_DB2010_TEST_CHUNK_BYTES || i + 1u == bytes)
        {
            chunk[used] = '\0';
            cnor_arm_semihost_write(chunk);
            used = 0;
        }
    }
    return lh_bool_true;
}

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
cnor_arm_test_fault(void)
{
    cnor_arm_semihost_write(CNOR_DB2010_TEST_FAULT_MESSAGE);
    finish(lh_null, lh_bool_false);
}

void
cnor_db2010_entry(void)
{
    cnor_test_machine_t machine = {{write_text, lh_null}, finish, lh_null};
    cnor_test_machine_run(&machine);
}
