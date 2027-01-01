/**
 * @file
 * @brief Hosted tests of the virtual mapping contract with a fake backend.
 */
#include "cnor/memory/virtual.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_virtual_t state = {0, {0, false, false}, false, false, 0};
    cnor_virtual_backend_t backend = {map, unmap, lookup, &state};
    cnor_virtual_t space;
    cnor_virtual_mapping_t mapping = {0, false, false};
    lh_test_require(test, cnor_virtual_init(&space, 4096, &backend));
    if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_virtual_init(NULL, 4096, &backend));
        lh_test_require(test, !cnor_virtual_init(&space, 0, &backend));
        lh_test_require(test, !cnor_virtual_init(&space, 3, &backend));
        lh_test_require(test, !cnor_virtual_init(&space, 4096, NULL));
        backend.lookup = NULL;
        lh_test_require(test, !cnor_virtual_init(&space, 4096, &backend));
    }
    else if (!strcmp(selected, "alignment"))
    {
        lh_test_require(test, !cnor_virtual_map(&space, 0x1001, 0x2000, true));
        lh_test_require(test, !cnor_virtual_map(&space, 0x1000, 0x2001, true));
        lh_test_require(test, !cnor_virtual_unmap(&space, 0x1001));
        lh_test_require(test, !state.requests);
    }
    else if (!strcmp(selected, "mapping"))
    {
        lh_test_require(test, cnor_virtual_map(&space, 0x1000, 0x2000, false));
        lh_test_require(test, cnor_virtual_lookup(&space, 0x1000, &mapping));
        lh_test_require(test, mapping.physical == 0x2000 && !mapping.writable && !mapping.user);
        lh_test_require(test, !cnor_virtual_lookup(&space, 0x2000, &mapping));
    }
    else if (!strcmp(selected, "user"))
    {
        lh_test_require(test, !cnor_virtual_map_user(&space, 0x1001, 0x2000, true));
        lh_test_require(test, !state.requests);
        lh_test_require(test, cnor_virtual_map_user(&space, 0x1000, 0x2000, false));
        lh_test_require(test, cnor_virtual_lookup(&space, 0x1000, &mapping));
        lh_test_require(test, mapping.user && !mapping.writable);
        lh_test_require(test, !cnor_virtual_map(&space, 0x1000, 0x2000, true));
        lh_test_require(test, cnor_virtual_lookup(&space, 0x1000, &mapping) && mapping.user &&
                                  !mapping.writable);
        lh_test_require(test, cnor_virtual_unmap(&space, 0x1000));
        lh_test_require(test, cnor_virtual_map(&space, 0x1000, 0x2000, true));
        lh_test_require(test, cnor_virtual_lookup(&space, 0x1000, &mapping) && !mapping.user &&
                                  mapping.writable);
    }
    else if (!strcmp(selected, "duplicate"))
    {
        lh_test_require(test, cnor_virtual_map(&space, 0x1000, 0x2000, true));
        lh_test_require(test, !cnor_virtual_map(&space, 0x1000, 0x3000, false));
        lh_test_require(test, cnor_virtual_lookup(&space, 0x1000, &mapping));
        lh_test_require(test, mapping.physical == 0x2000 && mapping.writable);
    }
    else if (!strcmp(selected, "unmap"))
    {
        lh_test_require(test, !cnor_virtual_unmap(&space, 0x1000));
        lh_test_require(test, cnor_virtual_map(&space, 0x1000, 0x2000, true));
        lh_test_require(test, cnor_virtual_unmap(&space, 0x1000));
        lh_test_require(test, !cnor_virtual_unmap(&space, 0x1000));
        lh_test_require(test, !cnor_virtual_lookup(&space, 0x1000, &mapping));
        lh_test_require(test, cnor_virtual_map(&space, 0x1000, 0x4000, false));
        lh_test_require(test, cnor_virtual_lookup(&space, 0x1000, &mapping) &&
                                  mapping.physical == 0x4000);
    }
    else if (!strcmp(selected, "offset"))
    {
        lh_test_require(test, cnor_virtual_map(&space, 0x1000, 0x2000, true));
        lh_test_require(test, cnor_virtual_lookup(&space, 0x1fff, &mapping));
        lh_test_require(test, mapping.physical == 0x2fff && mapping.writable);
    }
    else if (!strcmp(selected, "failure"))
    {
        state.fail = true;
        lh_test_require(test, !cnor_virtual_map(&space, 0x1000, 0x2000, true));
        lh_test_require(test, !cnor_virtual_lookup(&space, 0x1000, &mapping) && !mapping.physical);
        state.fail = false;
        lh_test_require(test, cnor_virtual_map(&space, 0x1000, 0x2000, true));
        state.mapping.physical = 0x2001;
        lh_test_require(test, !cnor_virtual_lookup(&space, 0x1000, &mapping) && !mapping.physical);
    }
    else if (!strcmp(selected, "wide"))
    {
        lh_u64_t base = UINT64_MAX - 0xfff;
        lh_test_require(test, cnor_virtual_map(&space, base, base, true));
        lh_test_require(test, cnor_virtual_lookup(&space, UINT64_MAX, &mapping));
        lh_test_require(test, mapping.physical == UINT64_MAX);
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
    lh_test_entry_initializer("virtual", "invalid", run_case),
    lh_test_entry_initializer("virtual", "alignment", run_case),
    lh_test_entry_initializer("virtual", "mapping", run_case),
    lh_test_entry_initializer("virtual", "duplicate", run_case),
    lh_test_entry_initializer("virtual", "unmap", run_case),
    lh_test_entry_initializer("virtual", "offset", run_case),
    lh_test_entry_initializer("virtual", "failure", run_case),
    lh_test_entry_initializer("virtual", "wide", run_case),
    lh_test_entry_initializer("virtual", "user", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
