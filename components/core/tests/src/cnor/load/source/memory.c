/**
 * @file memory.c
 * @brief Independent memory source validation and bounded reads.
 */
#include "cnor/load/source/memory.h"
#include "cnor/test/list.h"
#include "lh/core/null.h"
#include "lh/core/size/limits.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>

/**
 * @brief Read distinct named image buffers, including read-only bytes.
 * @param[in,out] test Running test.
 */
static void
test_complete(lh_test_t *test)
{
    static const lh_u8_t rom[] = {7, 9, 3};
    lh_u8_t ram[] = {5, 6};
    const cnor_load_source_memory_entry_t entries[] = {
        {"root", rom, sizeof(rom)},
        {"Root", ram, sizeof(ram)},
    };
    cnor_load_source_memory_t memory;
    lh_u8_t scratch[4] = {0, 0, 0, 99};
    lh_usize_t size = 0;
    lh_test_require(test, cnor_load_source_memory_init(&memory, entries, 2));
    lh_test_require(test,
                    cnor_load_source_read(&memory.source, "root", scratch, sizeof(scratch), &size));
    lh_test_require(test, size == 3 && scratch[0] == 7 && scratch[1] == 9 && scratch[2] == 3 &&
                              scratch[3] == 99);
    lh_test_require(test,
                    cnor_load_source_read(&memory.source, "Root", scratch, sizeof(scratch), &size));
    lh_test_require(test, size == 2 && scratch[0] == 5 && scratch[1] == 6 && scratch[2] == 3);
    scratch[0] = 42;
    lh_test_require(test, ram[0] == 5 && rom[0] == 7);
}

/**
 * @brief Missing locators and insufficient buffers never publish data.
 * @param[in,out] test Running test.
 */
static void
test_failed_read(lh_test_t *test)
{
    const lh_u8_t data[] = {10, 20, 30};
    const cnor_load_source_memory_entry_t entry = {"image", data, sizeof(data)};
    cnor_load_source_memory_t memory;
    lh_u8_t scratch[] = {99, 99, 99};
    lh_usize_t size = 77;
    lh_test_require(test, cnor_load_source_memory_init(&memory, &entry, 1));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "missing", scratch, 3, &size));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "", scratch, 3, &size));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "image", scratch, 2, &size));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "image", scratch, 0, &size));
    lh_test_require(test, size == 77 && scratch[0] == 99 && scratch[1] == 99 && scratch[2] == 99);
}

/**
 * @brief Reject invalid entries, duplicate names and oversized counts transactionally.
 * @param[in,out] test Running test.
 */
static void
test_invalid(lh_test_t *test)
{
    const lh_u8_t data[] = {10, 20};
    const cnor_load_source_memory_entry_t valid = {"image", data, sizeof(data)};
    cnor_load_source_memory_entry_t invalid[] = {valid, valid};
    cnor_load_source_memory_t memory;
    lh_usize_t size = 0;
    lh_u8_t scratch[2];
    lh_test_require(test, cnor_load_source_memory_init(&memory, &valid, 1));
    lh_test_require(test, !cnor_load_source_memory_init(lh_null, &valid, 1));
    lh_test_require(test, !cnor_load_source_memory_init(&memory, lh_null, 1));
    lh_test_require(test, !cnor_load_source_memory_init(&memory, &valid, LH_USIZE_T_MAX));
    lh_test_require(test, !cnor_load_source_memory_init(&memory, invalid, 2));
    invalid[1].locator = "";
    lh_test_require(test, !cnor_load_source_memory_init(&memory, invalid, 2));
    invalid[1].locator = lh_null;
    lh_test_require(test, !cnor_load_source_memory_init(&memory, invalid, 2));
    invalid[1].locator = "other";
    invalid[1].bytes = lh_null;
    lh_test_require(test, !cnor_load_source_memory_init(&memory, invalid, 2));
    invalid[1].bytes = data;
    invalid[1].size = 0;
    lh_test_require(test, !cnor_load_source_memory_init(&memory, invalid, 2));
    invalid[1].size = LH_USIZE_T_MAX;
    lh_test_require(test, !cnor_load_source_memory_init(&memory, invalid, 2));
    lh_test_require(test, memory.entries == &valid && memory.count == 1);
    lh_test_require(test, cnor_load_source_read(&memory.source, "image", scratch, 2, &size));
    lh_test_require(test, size == 2 && scratch[0] == 10 && scratch[1] == 20);
}

/**
 * @brief An empty catalog is valid but no locator resolves.
 * @param[in,out] test Running test.
 */
static void
test_empty(lh_test_t *test)
{
    cnor_load_source_memory_t memory;
    lh_u8_t scratch = 7;
    lh_usize_t size = 42;
    lh_test_require(test, cnor_load_source_memory_init(&memory, lh_null, 0));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "missing", &scratch, 1, &size));
    lh_test_require(test, size == 42 && scratch == 7);
}

/**
 * @brief A scratch range overlapping even a different image is rejected.
 * @param[in,out] test Running test.
 */
static void
test_overlap(lh_test_t *test)
{
    lh_u8_t a[] = {1, 2, 3, 4};
    lh_u8_t b[] = {7, 8, 9, 10};
    const cnor_load_source_memory_entry_t entries[] = {
        {"a", a, sizeof(a)},
        {"b", b, sizeof(b)},
    };
    cnor_load_source_memory_t memory;
    lh_usize_t size = 42;
    lh_test_require(test, cnor_load_source_memory_init(&memory, entries, 2));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "a", a, sizeof(a), &size));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "a", b, sizeof(b), &size));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "a", a + 1, sizeof(a) - 1, &size));
    lh_test_require(test, !cnor_load_source_read(&memory.source, "a", (lh_u8_t *)&memory,
                                                 sizeof(memory), &size));
    lh_test_require(test, size == 42 && a[0] == 1 && a[1] == 2 && b[0] == 7 && b[1] == 8);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("load.source.memory", "complete", test_complete),
    lh_test_entry_initializer("load.source.memory", "failed_read", test_failed_read),
    lh_test_entry_initializer("load.source.memory", "invalid", test_invalid),
    lh_test_entry_initializer("load.source.memory", "empty", test_empty),
    lh_test_entry_initializer("load.source.memory", "overlap", test_overlap),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
