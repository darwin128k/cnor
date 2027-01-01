/**
 * @file
 * @brief Hosted executable mapping extent and alignment tests.
 */
#include "cnor/dev/xip.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Execute one mapping contract test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_dev_xip_t map = {0x34000000u, 32, 4};
    lh_uaddr_t result = 0xa5;
    if (!strcmp(selected, "valid"))
    {
        lh_test_require(test, cnor_dev_xip_locate(&map, 28, 4, &result) && result == 0x3400001cu);
        map.base = 0;
        lh_test_require(test, cnor_dev_xip_locate(&map, 0, 4, &result) && result == 0);
    }
    else if (!strcmp(selected, "bounds"))
    {
        lh_test_require(test, !cnor_dev_xip_locate(&map, 32, 1, &result));
        lh_test_require(test, !cnor_dev_xip_locate(&map, 4, 0, &result));
        lh_test_require(test, !cnor_dev_xip_locate(&map, 28, 5, &result));
        lh_test_require(test, !cnor_dev_xip_locate(&map, 0, SIZE_MAX, &result));
        lh_test_require(test, result == 0xa5);
    }
    else if (!strcmp(selected, "alignment"))
    {
        lh_test_require(test, !cnor_dev_xip_locate(&map, 2, 4, &result));
        map.alignment = 3;
        lh_test_require(test, !cnor_dev_xip_locate(&map, 0, 4, &result));
        map.alignment = 0;
        lh_test_require(test, !cnor_dev_xip_locate(&map, 0, 4, &result));
        lh_test_require(test, result == 0xa5);
    }
    else if (!strcmp(selected, "overflow"))
    {
        map.base = UINTPTR_MAX - 3;
        map.length = 5;
        lh_test_require(test, !cnor_dev_xip_locate(&map, 0, 1, &result));
        map.length = 4;
        lh_test_require(test, cnor_dev_xip_locate(&map, 0, 4, &result));
        lh_test_require(test, result == UINTPTR_MAX - 3);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_dev_xip_locate(NULL, 0, 1, &result));
        lh_test_require(test, !cnor_dev_xip_locate(&map, 0, 1, NULL));
        map.length = 0;
        lh_test_require(test, !cnor_dev_xip_locate(&map, 0, 1, &result));
        lh_test_require(test, result == 0xa5);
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
    lh_test_entry_initializer("dev.xip", "valid", run_case),
    lh_test_entry_initializer("dev.xip", "bounds", run_case),
    lh_test_entry_initializer("dev.xip", "alignment", run_case),
    lh_test_entry_initializer("dev.xip", "overflow", run_case),
    lh_test_entry_initializer("dev.xip", "invalid", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
