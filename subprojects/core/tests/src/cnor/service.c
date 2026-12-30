/**
 * @file
 * @brief Hosted service tree, version matching and lease ownership tests.
 */
#include "cnor/service.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Fail the current test if a condition is false.
 * @param[in] condition Assertion expression.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Execute the selected service registry test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_service_registry_t registry;
    const cnor_service_t *slots[4];
    int v1 = 11, v2 = 22;
    cnor_service_capability_t caps[] = {{"test.clock", 1, &v1}, {"test.clock", 2, &v2}};
    uint32_t
        requires[
    ] = {2};
    cnor_service_t root = {1, 0, NULL, 0, NULL, 0};
    cnor_service_t clock = {2, 1, NULL, 0, caps, 2};
    cnor_service_t sibling = {3, 1, NULL, 0, NULL, 0};
    cnor_service_t client = {4, 0, requires, 1, NULL, 0};
    cnor_service_lease_t first = {0}, second = {0};
    uint32_t id = 99;
    CHECK(argc == 2);
    CHECK(cnor_service_init(&registry, slots, 4));
    if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_service_init(NULL, slots, 4));
        CHECK(!cnor_service_init(&registry, NULL, 4));
        CHECK(!cnor_service_init(&registry, slots, 0));
        CHECK(!cnor_service_init(&registry, slots, SIZE_MAX));
        CHECK(cnor_service_publish(&registry, NULL) == CNOR_SERVICE_INVALID);
        root.id = 0;
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_INVALID);
        root.id = 1;
        root.parent = 1;
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_INVALID);
        root.parent = 0;
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        clock.capabilities = NULL;
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        clock.capabilities = caps;
        caps[1].version = 1;
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        caps[1].version = 2;
        caps[1].interface = NULL;
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        caps[1].interface = &v2;
        caps[1].contract = "";
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_INVALID);
        CHECK(cnor_service_withdraw(&registry, 0) == CNOR_SERVICE_INVALID);
        CHECK(!cnor_service_child(&registry, 0, 0, NULL));
    }
    else if (!strcmp(argv[1], "tree"))
    {
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_DEPENDENCY);
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_DUPLICATE);
        CHECK(cnor_service_publish(&registry, &sibling) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        CHECK(cnor_service_child(&registry, 0, 0, &id) && id == 1);
        CHECK(cnor_service_child(&registry, 1, 0, &id) && id == 2);
        CHECK(cnor_service_child(&registry, 1, id, &id) && id == 3);
        CHECK(!cnor_service_child(&registry, 1, id, &id) && id == 3);
        CHECK(cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_BUSY);
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
        CHECK(cnor_service_child(&registry, 1, 0, &id) && id == 3);
        CHECK(cnor_service_withdraw(&registry, 3) == CNOR_SERVICE_OK);
        CHECK(cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
        CHECK(!cnor_service_child(&registry, 0, 0, &id));
    }
    else if (!strcmp(argv[1], "dependencies"))
    {
        CHECK(cnor_service_publish(&registry, &client) == CNOR_SERVICE_DEPENDENCY);
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        requires[0] = 4;
        CHECK(cnor_service_publish(&registry, &client) == CNOR_SERVICE_INVALID);
        requires[0] = 2;
        client.parent = 2;
        CHECK(cnor_service_publish(&registry, &client) == CNOR_SERVICE_INVALID);
        client.parent = 0;
        CHECK(cnor_service_publish(&registry, &client) == CNOR_SERVICE_OK);
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        CHECK(cnor_service_withdraw(&registry, 4) == CNOR_SERVICE_OK);
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        CHECK(cnor_service_init(&registry, slots, 1));
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_CAPACITY);
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_NOT_FOUND);
        CHECK(cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
    }
    else if (!strcmp(argv[1], "version"))
    {
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        CHECK(cnor_service_acquire(&registry, 2, "test.cloc", 1, &first) ==
              CNOR_SERVICE_NO_CAPABILITY);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 3, &first) ==
              CNOR_SERVICE_NO_CAPABILITY);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 0, &first) == CNOR_SERVICE_INVALID);
        CHECK(cnor_service_acquire(&registry, 3, "test.clock", 1, &first) ==
              CNOR_SERVICE_NOT_FOUND);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 2, &first) == CNOR_SERVICE_OK);
        CHECK(cnor_service_interface(&first) == &v2);
        CHECK(cnor_service_release(&first));
        CHECK(!cnor_service_interface(&first));
    }
    else if (!strcmp(argv[1], "leases"))
    {
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 1, &first) == CNOR_SERVICE_OK);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 2, &second) == CNOR_SERVICE_OK);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 2, &first) == CNOR_SERVICE_BUSY);
        CHECK(cnor_service_interface(&first) == &v1 && cnor_service_interface(&second) == &v2);
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        CHECK(cnor_service_release(&first) && cnor_service_release(&first));
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        CHECK(cnor_service_release(&second));
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 1, &first) == CNOR_SERVICE_OK);
        CHECK(cnor_service_release(&first));
    }
    else if (!strcmp(argv[1], "copied"))
    {
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        CHECK(cnor_service_acquire(&registry, 2, "test.clock", 1, &first) == CNOR_SERVICE_OK);
        second = first;
        CHECK(!cnor_service_release(&second));
        CHECK(!cnor_service_interface(&second));
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_BUSY);
        CHECK(cnor_service_release(&first));
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
    }
    else if (!strcmp(argv[1], "independent"))
    {
        cnor_service_registry_t other;
        const cnor_service_t *other_slots[2];
        CHECK(cnor_service_init(&other, other_slots, 2));
        CHECK(cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&registry, &clock) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&other, &root) == CNOR_SERVICE_OK);
        CHECK(cnor_service_publish(&other, &clock) == CNOR_SERVICE_OK);
        CHECK(cnor_service_acquire(&other, 2, "test.clock", 1, &first) == CNOR_SERVICE_OK);
        CHECK(cnor_service_withdraw(&registry, 2) == CNOR_SERVICE_OK);
        CHECK(cnor_service_withdraw(&other, 2) == CNOR_SERVICE_BUSY);
        CHECK(cnor_service_release(&first));
        CHECK(cnor_service_withdraw(&other, 2) == CNOR_SERVICE_OK);
    }
    else
    {
        return 2;
    }
    return 0;
}
