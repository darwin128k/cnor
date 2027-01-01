/**
 * @file
 * @brief Hosted memory-mapped NOR adapter tests using ordinary read-only bytes.
 */
#include "adapters/hardware/flash/nor/mapped/mapped.h"
#include "cnor/dev/flash/nor.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <stdint.h>
#include <string.h>

/**
 * @brief Execute a mapped-array read test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    const lh_u8_t array[] = {3, 5, 7, 9};
    lh_u8_t output[] = {0xa5, 0xa5, 0xa5, 0xa5};
    cnor_flash_nor_mapped_t mapped;
    lh_test_require(test, cnor_flash_nor_mapped_init(&mapped, (lh_uaddr_t)array, sizeof(array)));
    if (!strcmp(selected, "read"))
    {
        lh_test_require(test, cnor_dev_flash_nor_read(&mapped.nor, 1, output + 1, 2));
        lh_test_require(test,
                        output[0] == 0xa5 && output[1] == 5 && output[2] == 7 && output[3] == 0xa5);
        lh_test_require(test, cnor_dev_flash_nor_read(&mapped.nor, 4, NULL, 0));
        lh_test_require(test, !cnor_dev_flash_nor_read(&mapped.nor, 3, output, 2));
        lh_test_require(test, array[0] == 3 && array[1] == 5 && array[2] == 7 && array[3] == 9);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_flash_nor_mapped_init(NULL, (lh_uaddr_t)array, sizeof(array)));
        lh_test_require(test, !cnor_flash_nor_mapped_init(&mapped, 0, sizeof(array)));
        lh_test_require(test, !cnor_flash_nor_mapped_init(&mapped, (lh_uaddr_t)array, 0));
        lh_test_require(test, !cnor_flash_nor_mapped_init(&mapped, UINTPTR_MAX, 2));
        lh_test_require(test, mapped.base == (lh_uaddr_t)array && mapped.nor.context == &mapped);
        lh_test_require(test, !mapped.nor.read(mapped.nor.context, UINT64_MAX, output, 1));
        lh_test_require(test, output[0] == 0xa5);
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
    lh_test_entry_initializer("flash_nor_mapped", "read", run_case),
    lh_test_entry_initializer("flash_nor_mapped", "invalid", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
