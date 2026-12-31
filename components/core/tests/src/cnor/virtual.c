/**
 * @file
 * @brief Hosted tests of the virtual mapping contract with a fake backend.
 */
#include "cnor/memory/virtual.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
 * @brief Fake backend with one independently tracked page.
 */
struct cnor_test_virtual
{
    /**
     * @brief Mapped virtual page base.
     */
    lh_u64_t address;
    /**
     * @brief Backend result.
     */
    cnor_virtual_mapping_t mapping;
    /**
     * @brief Whether an entry exists.
     */
    lh_bool_t present;
    /**
     * @brief Injected mapping failure.
     */
    lh_bool_t fail;
    /**
     * @brief Number of map requests received.
     */
    unsigned requests;
};
/**
 * @brief Alias for the mock address space.
 */
typedef struct cnor_test_virtual cnor_test_virtual_t;

/**
 * @brief Install a single mapping in the fake backend.
 * @param[in,out] context Fake address space.
 * @param[in] virtual_base Requested virtual page.
 * @param[in] physical_base Requested physical page.
 * @param[in] writable Requested write permission.
 * @param[in] user Requested user visibility.
 * @return true on success, false for a full slot or injected failure.
 */
static lh_bool_t
map(void *context, lh_u64_t virtual_base, lh_u64_t physical_base, lh_bool_t writable,
    lh_bool_t user)
{
    cnor_test_virtual_t *state = context;
    ++state->requests;
    if (state->present || state->fail)
    {
        return false;
    }
    state->address = virtual_base;
    state->mapping.physical = physical_base;
    state->mapping.writable = writable;
    state->mapping.user = user;
    state->present = true;
    return true;
}

/**
 * @brief Clear the specified fake mapping.
 * @param[in,out] context Fake address space.
 * @param[in] virtual_base Requested virtual page.
 * @return true when the entry exists and is removed.
 */
static lh_bool_t
unmap(void *context, lh_u64_t virtual_base)
{
    cnor_test_virtual_t *state = context;
    if (!state->present || state->address != virtual_base)
    {
        return false;
    }
    state->present = false;
    return true;
}

/**
 * @brief Inspect the fake backend entry.
 * @param[in] context Fake address space.
 * @param[in] virtual_base Requested virtual page.
 * @param[out] mapping Writable decoded entry.
 * @return true when the requested page is present.
 */
static lh_bool_t
lookup(void *context, lh_u64_t virtual_base, cnor_virtual_mapping_t *mapping)
{
    cnor_test_virtual_t *state = context;
    if (!state->present || state->address != virtual_base)
    {
        return false;
    }
    *mapping = state->mapping;
    return true;
}

/**
 * @brief Execute the selected fake-backend test.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the selected test.
 * @return Zero for success, nonzero for failed or unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_test_virtual_t state = {0, {0, false, false}, false, false, 0};
    cnor_virtual_backend_t backend = {map, unmap, lookup, &state};
    cnor_virtual_t space;
    cnor_virtual_mapping_t mapping = {0, false, false};
    CHECK(argc == 2);
    CHECK(cnor_virtual_init(&space, 4096, &backend));
    if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_virtual_init(NULL, 4096, &backend));
        CHECK(!cnor_virtual_init(&space, 0, &backend));
        CHECK(!cnor_virtual_init(&space, 3, &backend));
        CHECK(!cnor_virtual_init(&space, 4096, NULL));
        backend.lookup = NULL;
        CHECK(!cnor_virtual_init(&space, 4096, &backend));
    }
    else if (!strcmp(argv[1], "alignment"))
    {
        CHECK(!cnor_virtual_map(&space, 0x1001, 0x2000, true));
        CHECK(!cnor_virtual_map(&space, 0x1000, 0x2001, true));
        CHECK(!cnor_virtual_unmap(&space, 0x1001));
        CHECK(!state.requests);
    }
    else if (!strcmp(argv[1], "mapping"))
    {
        CHECK(cnor_virtual_map(&space, 0x1000, 0x2000, false));
        CHECK(cnor_virtual_lookup(&space, 0x1000, &mapping));
        CHECK(mapping.physical == 0x2000 && !mapping.writable && !mapping.user);
        CHECK(!cnor_virtual_lookup(&space, 0x2000, &mapping));
    }
    else if (!strcmp(argv[1], "user"))
    {
        CHECK(!cnor_virtual_map_user(&space, 0x1001, 0x2000, true));
        CHECK(!state.requests);
        CHECK(cnor_virtual_map_user(&space, 0x1000, 0x2000, false));
        CHECK(cnor_virtual_lookup(&space, 0x1000, &mapping));
        CHECK(mapping.user && !mapping.writable);
        CHECK(!cnor_virtual_map(&space, 0x1000, 0x2000, true));
        CHECK(cnor_virtual_lookup(&space, 0x1000, &mapping) && mapping.user && !mapping.writable);
        CHECK(cnor_virtual_unmap(&space, 0x1000));
        CHECK(cnor_virtual_map(&space, 0x1000, 0x2000, true));
        CHECK(cnor_virtual_lookup(&space, 0x1000, &mapping) && !mapping.user && mapping.writable);
    }
    else if (!strcmp(argv[1], "duplicate"))
    {
        CHECK(cnor_virtual_map(&space, 0x1000, 0x2000, true));
        CHECK(!cnor_virtual_map(&space, 0x1000, 0x3000, false));
        CHECK(cnor_virtual_lookup(&space, 0x1000, &mapping));
        CHECK(mapping.physical == 0x2000 && mapping.writable);
    }
    else if (!strcmp(argv[1], "unmap"))
    {
        CHECK(!cnor_virtual_unmap(&space, 0x1000));
        CHECK(cnor_virtual_map(&space, 0x1000, 0x2000, true));
        CHECK(cnor_virtual_unmap(&space, 0x1000));
        CHECK(!cnor_virtual_unmap(&space, 0x1000));
        CHECK(!cnor_virtual_lookup(&space, 0x1000, &mapping));
        CHECK(cnor_virtual_map(&space, 0x1000, 0x4000, false));
        CHECK(cnor_virtual_lookup(&space, 0x1000, &mapping) && mapping.physical == 0x4000);
    }
    else if (!strcmp(argv[1], "offset"))
    {
        CHECK(cnor_virtual_map(&space, 0x1000, 0x2000, true));
        CHECK(cnor_virtual_lookup(&space, 0x1fff, &mapping));
        CHECK(mapping.physical == 0x2fff && mapping.writable);
    }
    else if (!strcmp(argv[1], "failure"))
    {
        state.fail = true;
        CHECK(!cnor_virtual_map(&space, 0x1000, 0x2000, true));
        CHECK(!cnor_virtual_lookup(&space, 0x1000, &mapping) && !mapping.physical);
        state.fail = false;
        CHECK(cnor_virtual_map(&space, 0x1000, 0x2000, true));
        state.mapping.physical = 0x2001;
        CHECK(!cnor_virtual_lookup(&space, 0x1000, &mapping) && !mapping.physical);
    }
    else if (!strcmp(argv[1], "wide"))
    {
        lh_u64_t base = UINT64_MAX - 0xfff;
        CHECK(cnor_virtual_map(&space, base, base, true));
        CHECK(cnor_virtual_lookup(&space, UINT64_MAX, &mapping));
        CHECK(mapping.physical == UINT64_MAX);
    }
    else
    {
        return 2;
    }
    return 0;
}
