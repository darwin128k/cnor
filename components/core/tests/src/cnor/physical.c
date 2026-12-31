/**
 * @file
 * @brief Hosted physical page allocation and normalized map tests.
 */
#include "cnor/memory/physical.h"
#include "cnor/memory/map.h"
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
 * @brief Execute the selected physical allocator test.
 * @param[in] argc Argument count.
 * @param[in] argv Test-name argument.
 * @return Zero for success, nonzero for failed or unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_memory_range_t map[] = {{0x1000, 0x4000, CNOR_MEMORY_AVAILABLE},
                                 {0x5000, 0x1000, CNOR_MEMORY_DEVICE}};
    cnor_physical_page_t pages[4];
    cnor_memory_span_t reserved[] = {{0x1fff, 2}, {0x4000, 1}, {0x2000, 4}};
    cnor_physical_config_t config = {{0x1000, 0x4000}, 0x1000, map, 2, NULL, 0};
    cnor_physical_t state;
    uint64_t address = 0;
    CHECK(argc == 2);
    if (!strcmp(argv[1], "map"))
    {
        CHECK(cnor_memory_map_validate(map, 2));
        CHECK(!cnor_memory_map_validate(NULL, 2));
        map[1].base = 0x4fff;
        CHECK(!cnor_memory_map_validate(map, 2));
        map[1].base = UINT64_MAX;
        CHECK(!cnor_memory_map_validate(map, 2));
        map[1].base = 0x5000;
        map[1].kind = (cnor_memory_kind_t)0;
        CHECK(!cnor_memory_map_validate(map, 2));
    }
    else if (!strcmp(argv[1], "alignment"))
    {
        map[0].base = 0x1001;
        map[0].size = 0x3ffe;
        CHECK(cnor_physical_init(&state, pages, 4, &config));
        CHECK(cnor_physical_allocate(&state, &address) && address == 0x2000);
        CHECK(cnor_physical_allocate(&state, &address) && address == 0x3000);
        CHECK(!cnor_physical_allocate(&state, &address));
    }
    else if (!strcmp(argv[1], "reservation"))
    {
        config.reserved = reserved;
        config.reserved_count = 3;
        CHECK(cnor_physical_init(&state, pages, 4, &config));
        CHECK(cnor_physical_allocate(&state, &address) && address == 0x3000);
        CHECK(!cnor_physical_allocate(&state, &address));
        CHECK(!cnor_physical_release(&state, 0x2000));
    }
    else if (!strcmp(argv[1], "exhaustion"))
    {
        CHECK(cnor_physical_init(&state, pages, 4, &config));
        for (size_t i = 0; i < 4; ++i)
        {
            CHECK(cnor_physical_allocate(&state, &address) && address == 0x1000 * (i + 1));
        }
        CHECK(!cnor_physical_allocate(&state, &address) && address == 0x4000);
    }
    else if (!strcmp(argv[1], "release"))
    {
        CHECK(cnor_physical_init(&state, pages, 4, &config));
        CHECK(!cnor_physical_release(&state, 0x1000));
        CHECK(cnor_physical_allocate(&state, &address) && address == 0x1000);
        CHECK(!cnor_physical_release(&state, 0x1001));
        CHECK(!cnor_physical_release(&state, 0));
        CHECK(!cnor_physical_release(&state, 0x5000));
        CHECK(cnor_physical_release(&state, address));
        CHECK(!cnor_physical_release(&state, address));
        CHECK(cnor_physical_allocate(&state, &address) && address == 0x1000);
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        pages[0] = CNOR_PHYSICAL_ALLOCATED;
        CHECK(!cnor_physical_init(&state, pages, 3, &config));
        CHECK(pages[0] == CNOR_PHYSICAL_ALLOCATED);
        CHECK(cnor_physical_init(&state, pages, 4, &config));
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_physical_init(NULL, pages, 4, &config));
        CHECK(!cnor_physical_init(&state, NULL, 4, &config));
        CHECK(!cnor_physical_init(&state, pages, 4, NULL));
        config.page_size = 3;
        CHECK(!cnor_physical_init(&state, pages, 4, &config));
        config.page_size = 0x1000;
        config.arena.base = 0x1001;
        CHECK(!cnor_physical_init(&state, pages, 4, &config));
        config.arena.base = UINT64_MAX - 0xfff;
        CHECK(!cnor_physical_init(&state, pages, 4, &config));
        config.arena.base = 0x1000;
        config.reserved_count = 1;
        CHECK(!cnor_physical_init(&state, pages, 4, &config));
        config.reserved = reserved;
        reserved[0].base = UINT64_MAX;
        CHECK(!cnor_physical_init(&state, pages, 4, &config));
    }
    else if (!strcmp(argv[1], "high"))
    {
        map[0].base = UINT64_C(0x100000000);
        config.arena.base = map[0].base;
        config.map_count = 1;
        CHECK(cnor_physical_init(&state, pages, 4, &config));
        CHECK(cnor_physical_allocate(&state, &address) && address == config.arena.base);
        CHECK(cnor_physical_release(&state, address));
    }
    else if (!strcmp(argv[1], "holes"))
    {
        map[0].size = 0x1000;
        map[1].base = 0x3000;
        map[1].size = 0x1000;
        CHECK(cnor_physical_init(&state, pages, 4, &config));
        CHECK(cnor_physical_allocate(&state, &address) && address == 0x1000);
        CHECK(!cnor_physical_allocate(&state, &address));
        CHECK(!cnor_physical_release(&state, 0x3000));
    }
    else if (!strcmp(argv[1], "empty"))
    {
        map[0].kind = CNOR_MEMORY_RESERVED;
        CHECK(cnor_physical_init(&state, pages, 4, &config));
        CHECK(!cnor_physical_allocate(&state, &address));
        CHECK(!cnor_physical_release(&state, 0x1000));
    }
    else
    {
        return 2;
    }
    return 0;
}
