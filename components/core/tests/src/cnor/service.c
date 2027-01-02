/**
 * @file
 * @brief Hosted service tree, version matching and lease ownership tests.
 */
#include "cnor/service.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Execute the selected service registry test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_service_registry_t registry;
    const cnor_service_t *slots[4];
    int v1 = 11, v2 = 22;
    cnor_service_capability_t caps[] = {{"test.clock", 1, &v1}, {"test.clock", 2, &v2}};
    lh_u32_t
        requires[
    ] = {2};
    cnor_service_t root = {1, 0, NULL, 0, NULL, 0};
    cnor_service_t clock = {2, 1, NULL, 0, caps, 2};
    cnor_service_t sibling = {3, 1, NULL, 0, NULL, 0};
    cnor_service_t client = {4, 0, requires, 1, NULL, 0};
    cnor_service_lease_t first = {0}, second = {0};
    lh_u32_t id = 99;
    lh_test_require(test, cnor_service_init(&registry, slots, 4));
    if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_service_init(NULL, slots, 4));
        lh_test_require(test, !cnor_service_init(&registry, NULL, 4));
        lh_test_require(test, !cnor_service_init(&registry, slots, 0));
        lh_test_require(test, !cnor_service_init(&registry, slots, SIZE_MAX));
        lh_test_require(test, cnor_service_publish(&registry, NULL) == CNOR_SERVICE_INVALID);
        root.id = 0;
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_INVALID);
        root.id = 1;
        root.parent = 1;
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_INVALID);
        root.parent = 0;
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        clock.capabilities = NULL;
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        clock.capabilities = caps;
        caps[1].version = 1;
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        caps[1].version = 2;
        caps[1].interface = NULL;
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        caps[1].interface = &v2;
        caps[1].contract = "";
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        lh_test_require(test, cnor_service_withdraw(&registry, 0) == CNOR_SERVICE_INVALID);
        lh_test_require(test, !cnor_service_child(&registry, 0, 0, NULL));
    }
    else if (!strcmp(selected, "tree"))
    {
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_DEPENDENCY);
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_DUPLICATE);
        lh_test_require(test, cnor_service_publish(&registry, &sibling) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_child(&registry, 0, 0, &id) && id == 1);
        lh_test_require(test, cnor_service_child(&registry, 1, 0, &id) && id == 2);
        lh_test_require(test, cnor_service_child(&registry, 1, id, &id) && id == 3);
        lh_test_require(test, !cnor_service_child(&registry, 1, id, &id) && id == 3);
        lh_test_require(test, cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_BUSY);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_child(&registry, 1, 0, &id) && id == 3);
        lh_test_require(test, cnor_service_withdraw(&registry, 3) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
        lh_test_require(test, !cnor_service_child(&registry, 0, 0, &id));
    }
    else if (!strcmp(selected, "dependencies"))
    {
        lh_test_require(test, cnor_service_publish(&registry, &client) == CNOR_SERVICE_DEPENDENCY);
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        requires[0] = 4;
        lh_test_require(test, cnor_service_publish(&registry, &client) == CNOR_SERVICE_INVALID);
        requires[0] = 2;
        client.parent = 2;
        lh_test_require(test, cnor_service_publish(&registry, &client) == CNOR_SERVICE_INVALID);
        client.parent = 0;
        lh_test_require(test, cnor_service_publish(&registry, &client) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        lh_test_require(test, cnor_service_withdraw(&registry, 4) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
    }
    else if (!strcmp(selected, "capacity"))
    {
        lh_test_require(test, cnor_service_init(&registry, slots, 1));
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_CAPACITY);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_NOT_FOUND);
        lh_test_require(test, cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
    }
    else if (!strcmp(selected, "version"))
    {
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.cloc", 1, &first) ==
                                  CNOR_SERVICE_NO_CAPABILITY);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 3, &first) ==
                                  CNOR_SERVICE_NO_CAPABILITY);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 0, &first) ==
                                  CNOR_SERVICE_INVALID);
        lh_test_require(test, cnor_service_acquire(&registry, 3, "test.clock", 1, &first) ==
                                  CNOR_SERVICE_NOT_FOUND);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 2, &first) ==
                                  CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_interface(&first) == &v2);
        lh_test_require(test, cnor_service_release(&first));
        lh_test_require(test, !cnor_service_interface(&first));
    }
    else if (!strcmp(selected, "leases"))
    {
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 1, &first) ==
                                  CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 2, &second) ==
                                  CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 2, &first) ==
                                  CNOR_SERVICE_BUSY);
        lh_test_require(test, cnor_service_interface(&first) == &v1 &&
                                  cnor_service_interface(&second) == &v2);
        lh_test_require(test, cnor_service_ref_count(&registry, 2) == 2 &&
                                  cnor_service_ref_count(&registry, 1) == 0 &&
                                  cnor_service_ref_count(&registry, 0) == 2);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        lh_test_require(test, cnor_service_release(&first) && cnor_service_release(&first));
        lh_test_require(test, cnor_service_ref_count(&registry, 2) == 1);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        lh_test_require(test, cnor_service_release(&second));
        lh_test_require(test, cnor_service_ref_count(&registry, 0) == 0);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 1, &first) ==
                                  CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_release(&first));
    }
    else if (!strcmp(selected, "copied"))
    {
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_acquire(&registry, 2, "test.clock", 1, &first) ==
                                  CNOR_SERVICE_OK);
        second = first;
        lh_test_require(test, !cnor_service_release(&second));
        lh_test_require(test, cnor_service_ref_count(&registry, 2) == 1);
        lh_test_require(test, !cnor_service_interface(&second));
        cnor_service_registry_t copy = registry;
        lh_test_require(test, cnor_service_withdraw(&copy, 2) == CNOR_SERVICE_INVALID);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        lh_test_require(test, cnor_service_release(&first));
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
    }
    else if (!strcmp(selected, "independent"))
    {
        cnor_service_registry_t other;
        const cnor_service_t *other_slots[2];
        lh_test_require(test, cnor_service_init(&other, other_slots, 2));
        lh_test_require(test, cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&other, &root) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_publish(&other, &clock) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_acquire(&other, 2, "test.clock", 1, &first) ==
                                  CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_withdraw(&other, 2) == CNOR_SERVICE_BUSY);
        lh_test_require(test, cnor_service_release(&first));
        lh_test_require(test, cnor_service_withdraw(&other, 2) == CNOR_SERVICE_OK);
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
    lh_test_entry_initializer("service", "invalid", run_case),
    lh_test_entry_initializer("service", "tree", run_case),
    lh_test_entry_initializer("service", "dependencies", run_case),
    lh_test_entry_initializer("service", "capacity", run_case),
    lh_test_entry_initializer("service", "version", run_case),
    lh_test_entry_initializer("service", "leases", run_case),
    lh_test_entry_initializer("service", "copied", run_case),
    lh_test_entry_initializer("service", "independent", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
