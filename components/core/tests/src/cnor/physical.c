/**
 * @file
 * @brief Hosted physical page allocation and normalized map tests.
 */
#include "cnor/memory/physical.h"
#include "cnor/memory/map.h"
#include "cnor/test/list.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Execute the selected physical allocator test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_memory_range_t map[] = {{0x1000, 0x4000, CNOR_MEMORY_AVAILABLE},
                                 {0x5000, 0x1000, CNOR_MEMORY_DEVICE}};
    cnor_physical_page_t pages[4];
    cnor_memory_span_t reserved[] = {{0x1fff, 2}, {0x4000, 1}, {0x2000, 4}};
    cnor_physical_config_t config = {{0x1000, 0x4000}, 0x1000, map, 2, NULL, 0};
    cnor_physical_t state;
    lh_u64_t address = 0;
    if (!strcmp(selected, "map"))
    {
        lh_test_require(test, cnor_memory_map_validate(map, 2));
        lh_test_require(test, !cnor_memory_map_validate(NULL, 2));
        map[1].base = 0x4fff;
        lh_test_require(test, !cnor_memory_map_validate(map, 2));
        map[1].base = UINT64_MAX;
        lh_test_require(test, !cnor_memory_map_validate(map, 2));
        map[1].base = 0x5000;
        map[1].kind = (cnor_memory_kind_t)0;
        lh_test_require(test, !cnor_memory_map_validate(map, 2));
    }
    else if (!strcmp(selected, "alignment"))
    {
        map[0].base = 0x1001;
        map[0].size = 0x3ffe;
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
        lh_test_require(test, cnor_physical_allocate(&state, &address) && address == 0x2000);
        lh_test_require(test, cnor_physical_allocate(&state, &address) && address == 0x3000);
        lh_test_require(test, !cnor_physical_allocate(&state, &address));
    }
    else if (!strcmp(selected, "reservation"))
    {
        config.reserved = reserved;
        config.reserved_count = 3;
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
        lh_test_require(test, cnor_physical_allocate(&state, &address) && address == 0x3000);
        lh_test_require(test, !cnor_physical_allocate(&state, &address));
        lh_test_require(test, !cnor_physical_release(&state, 0x2000));
    }
    else if (!strcmp(selected, "exhaustion"))
    {
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
        for (lh_usize_t i = 0; i < 4; ++i)
        {
            lh_test_require(test, cnor_physical_allocate(&state, &address) &&
                                      address == 0x1000 * (i + 1));
        }
        lh_test_require(test, !cnor_physical_allocate(&state, &address) && address == 0x4000);
    }
    else if (!strcmp(selected, "release"))
    {
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
        lh_test_require(test, !cnor_physical_release(&state, 0x1000));
        lh_test_require(test, cnor_physical_allocate(&state, &address) && address == 0x1000);
        lh_test_require(test, !cnor_physical_release(&state, 0x1001));
        lh_test_require(test, !cnor_physical_release(&state, 0));
        lh_test_require(test, !cnor_physical_release(&state, 0x5000));
        lh_test_require(test, cnor_physical_release(&state, address));
        lh_test_require(test, !cnor_physical_release(&state, address));
        lh_test_require(test, cnor_physical_allocate(&state, &address) && address == 0x1000);
    }
    else if (!strcmp(selected, "capacity"))
    {
        pages[0] = CNOR_PHYSICAL_ALLOCATED;
        lh_test_require(test, !cnor_physical_init(&state, pages, 3, &config));
        lh_test_require(test, pages[0] == CNOR_PHYSICAL_ALLOCATED);
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_physical_init(NULL, pages, 4, &config));
        lh_test_require(test, !cnor_physical_init(&state, NULL, 4, &config));
        lh_test_require(test, !cnor_physical_init(&state, pages, 4, NULL));
        config.page_size = 3;
        lh_test_require(test, !cnor_physical_init(&state, pages, 4, &config));
        config.page_size = 0x1000;
        config.arena.base = 0x1001;
        lh_test_require(test, !cnor_physical_init(&state, pages, 4, &config));
        config.arena.base = UINT64_MAX - 0xfff;
        lh_test_require(test, !cnor_physical_init(&state, pages, 4, &config));
        config.arena.base = 0x1000;
        config.reserved_count = 1;
        lh_test_require(test, !cnor_physical_init(&state, pages, 4, &config));
        config.reserved = reserved;
        reserved[0].base = UINT64_MAX;
        lh_test_require(test, !cnor_physical_init(&state, pages, 4, &config));
    }
    else if (!strcmp(selected, "high"))
    {
        map[0].base = UINT64_C(0x100000000);
        config.arena.base = map[0].base;
        config.map_count = 1;
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
        lh_test_require(test,
                        cnor_physical_allocate(&state, &address) && address == config.arena.base);
        lh_test_require(test, cnor_physical_release(&state, address));
    }
    else if (!strcmp(selected, "holes"))
    {
        map[0].size = 0x1000;
        map[1].base = 0x3000;
        map[1].size = 0x1000;
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
        lh_test_require(test, cnor_physical_allocate(&state, &address) && address == 0x1000);
        lh_test_require(test, !cnor_physical_allocate(&state, &address));
        lh_test_require(test, !cnor_physical_release(&state, 0x3000));
    }
    else if (!strcmp(selected, "empty"))
    {
        map[0].kind = CNOR_MEMORY_RESERVED;
        lh_test_require(test, cnor_physical_init(&state, pages, 4, &config));
        lh_test_require(test, !cnor_physical_allocate(&state, &address));
        lh_test_require(test, !cnor_physical_release(&state, 0x1000));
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
    lh_test_entry_initializer("physical", "map", run_case),
    lh_test_entry_initializer("physical", "alignment", run_case),
    lh_test_entry_initializer("physical", "reservation", run_case),
    lh_test_entry_initializer("physical", "exhaustion", run_case),
    lh_test_entry_initializer("physical", "release", run_case),
    lh_test_entry_initializer("physical", "capacity", run_case),
    lh_test_entry_initializer("physical", "invalid", run_case),
    lh_test_entry_initializer("physical", "high", run_case),
    lh_test_entry_initializer("physical", "empty", run_case),
    lh_test_entry_initializer("physical", "holes", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
