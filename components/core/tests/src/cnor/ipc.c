/**
 * @file
 * @brief Hosted bounded mailbox ownership and FIFO tests.
 */
#include "cnor/ipc.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Execute the selected mailbox test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_ipc_t box;
    cnor_ipc_message_t slots[2], result = {99, 99};
    lh_test_require(test, cnor_ipc_init(&box, 1, slots, 2));
    if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_ipc_init(NULL, 1, slots, 2));
        lh_test_require(test, !cnor_ipc_init(&box, 0, slots, 2));
        lh_test_require(test, !cnor_ipc_init(&box, 1, NULL, 2));
        lh_test_require(test, !cnor_ipc_init(&box, 1, slots, 0));
        lh_test_require(test, !cnor_ipc_send(&box, 0, 5));
        lh_test_require(test, !cnor_ipc_send(NULL, 1, 5));
        lh_test_require(test, !cnor_ipc_receive(NULL, 1, &result));
        lh_test_require(test, !cnor_ipc_receive(&box, 1, NULL));
    }
    else if (!strcmp(selected, "empty"))
    {
        lh_test_require(test, !cnor_ipc_receive(&box, 1, &result));
        lh_test_require(test, result.sender == 99 && result.value == 99);
    }
    else if (!strcmp(selected, "ownership"))
    {
        lh_test_require(test, cnor_ipc_send(&box, 2, 42));
        lh_test_require(test, !cnor_ipc_receive(&box, 2, &result));
        lh_test_require(test, result.sender == 99 && result.value == 99);
        lh_test_require(test, cnor_ipc_receive(&box, 1, &result));
        lh_test_require(test, result.sender == 2 && result.value == 42);
    }
    else if (!strcmp(selected, "wrap"))
    {
        lh_test_require(test, cnor_ipc_send(&box, 2, 40));
        lh_test_require(test, cnor_ipc_send(&box, 3, 41));
        lh_test_require(test, !cnor_ipc_send(&box, 4, 42));
        lh_test_require(test, cnor_ipc_receive(&box, 1, &result));
        lh_test_require(test, result.sender == 2 && result.value == 40);
        lh_test_require(test, cnor_ipc_send(&box, 4, 42));
        lh_test_require(test, cnor_ipc_receive(&box, 1, &result));
        lh_test_require(test, result.sender == 3 && result.value == 41);
        lh_test_require(test, cnor_ipc_receive(&box, 1, &result));
        lh_test_require(test, result.sender == 4 && result.value == 42);
        lh_test_require(test, !cnor_ipc_receive(&box, 1, &result));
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
    lh_test_entry_initializer("ipc", "invalid", run_case),
    lh_test_entry_initializer("ipc", "empty", run_case),
    lh_test_entry_initializer("ipc", "ownership", run_case),
    lh_test_entry_initializer("ipc", "wrap", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
