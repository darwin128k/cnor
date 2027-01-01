/**
 * @file
 * @brief Hosted NOR bounds, transfer and provider failure tests.
 */
#include "cnor/dev/flash/nor.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Record callback invocations and inject a transfer failure.
 */
struct fixture
{
    /**
     * @brief Number of provider calls.
     */
    unsigned calls;
    /**
     * @brief Last offset delivered to the provider.
     */
    lh_u64_t offset;
    /**
     * @brief Inject a failed transfer.
     */
    lh_bool_t fail;
};

/**
 * @brief Generate bytes and record the requested interval.
 * @param[in,out] context Fixture state.
 * @param[in] offset Requested offset.
 * @param[out] data Writable bytes.
 * @param[in] size Requested size.
 * @return true unless a failure is injected.
 */
static lh_bool_t
read_fixture(void *context, lh_u64_t offset, lh_u8_t *data, lh_usize_t size)
{
    struct fixture *f = context;
    ++f->calls;
    f->offset = offset;
    for (lh_usize_t i = 0; i < size; ++i)
    {
        data[i] = (lh_u8_t)(offset + i);
    }
    return !f->fail;
}

/**
 * @brief Execute an independent NOR contract test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    struct fixture f = {0, 0, lh_bool_false};
    cnor_dev_flash_nor_t nor = {UINT64_MAX, read_fixture, &f};
    lh_u8_t bytes[4] = {0xa5, 0xa5, 0xa5, 0xa5};
    if (!strcmp(selected, "read"))
    {
        lh_test_require(test, cnor_dev_flash_nor_read(&nor, UINT64_MAX - 2, bytes + 1, 2));
        lh_test_require(test, f.calls == 1 && f.offset == UINT64_MAX - 2);
        lh_test_require(test, bytes[0] == 0xa5 && bytes[1] == 0xfd && bytes[2] == 0xfe &&
                                  bytes[3] == 0xa5);
    }
    else if (!strcmp(selected, "bounds"))
    {
        lh_test_require(test, !cnor_dev_flash_nor_read(&nor, UINT64_MAX - 1, bytes, 2));
        lh_test_require(test, !cnor_dev_flash_nor_read(&nor, UINT64_MAX, bytes, 1));
        lh_test_require(test, cnor_dev_flash_nor_read(&nor, UINT64_MAX, NULL, 0));
        lh_test_require(test, !cnor_dev_flash_nor_read(&nor, 0, NULL, 1));
        nor.capacity = 4;
        lh_test_require(test, !cnor_dev_flash_nor_read(&nor, 5, NULL, 0));
        lh_test_require(test, f.calls == 0 && bytes[0] == 0xa5);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_dev_flash_nor_read(NULL, 0, bytes, 1));
        nor.capacity = 0;
        lh_test_require(test, !cnor_dev_flash_nor_read(&nor, 0, bytes, 1));
        nor.capacity = 4;
        nor.read = NULL;
        lh_test_require(test, !cnor_dev_flash_nor_read(&nor, 0, bytes, 1));
        lh_test_require(test, f.calls == 0);
    }
    else if (!strcmp(selected, "failure"))
    {
        f.fail = lh_bool_true;
        lh_test_require(test, !cnor_dev_flash_nor_read(&nor, 9, bytes, 1));
        lh_test_require(test, f.calls == 1 && bytes[0] == 9);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("dev.flash_nor", "read", run_case),
    lh_test_entry_initializer("dev.flash_nor", "bounds", run_case),
    lh_test_entry_initializer("dev.flash_nor", "invalid", run_case),
    lh_test_entry_initializer("dev.flash_nor", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
