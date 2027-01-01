/**
 * @file
 * @brief Hosted tests of the Multiboot memory adapter.
 */
#include "adapters/boot/multiboot/command.h"
#include "adapters/boot/multiboot/memory.h"
#include "adapters/boot/multiboot/layout.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Full size of a minimum record.
 */
#ifndef TEST_RECORD_SIZE
#    define TEST_RECORD_SIZE (CNOR_MULTIBOOT_ENTRY_PREFIX + CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN)
#endif /* TEST_RECORD_SIZE */

/**
 * @brief Write a little-endian fixture value.
 * @param[out] data Writable byte sequence.
 * @param[in] value Fixture value.
 * @param[in] size Number of bytes to write.
 */
static void
write_fixture(lh_u8_t *data, lh_u64_t value, lh_usize_t size)
{
    for (lh_usize_t i = 0; i < size; ++i)
    {
        data[i] = (lh_u8_t)(value >> (i * CNOR_MULTIBOOT_OCTET_BITS));
    }
}

/**
 * @brief Populate the minimum record format.
 * @param[out] data Destination of at least TEST_RECORD_SIZE bytes.
 * @param[in] base Physical base address.
 * @param[in] length Length in bytes.
 * @param[in] kind Raw memory type.
 */
static void
record(lh_u8_t *data, lh_u64_t base, lh_u64_t length, lh_u32_t kind)
{
    write_fixture(data, CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN, sizeof(lh_u32_t));
    write_fixture(data + CNOR_MULTIBOOT_ENTRY_BASE_OFFSET, base, sizeof(base));
    write_fixture(data + CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET, length, sizeof(length));
    write_fixture(data + CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET, kind, sizeof(kind));
}

/**
 * @brief Select and run a test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t bytes[TEST_RECORD_SIZE * 2u];
    cnor_memory_range_t ranges[2];
    lh_usize_t count = 0;
    record(bytes, 4096, 4096, CNOR_MULTIBOOT_MEMORY_AVAILABLE);
    record(bytes + TEST_RECORD_SIZE, 0, 4096, 2);
    if (!strcmp(selected, "sorted"))
    {
        lh_test_require(test,
                        cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 2, &count));
        lh_test_require(test, count == 2 && ranges[0].base == 0 &&
                                  ranges[0].kind == CNOR_MEMORY_RESERVED);
        lh_test_require(test, ranges[1].base == 4096 && ranges[1].kind == CNOR_MEMORY_AVAILABLE);
    }
    else if (!strcmp(selected, "truncated"))
    {
        lh_test_require(test,
                        !cnor_multiboot_memory_decode(bytes, sizeof(bytes) - 1, ranges, 2, &count));
        lh_test_require(test, count == 0);
    }
    else if (!strcmp(selected, "capacity"))
    {
        lh_test_require(test,
                        !cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 1, &count));
        lh_test_require(test, count == 0);
    }
    else if (!strcmp(selected, "overlap"))
    {
        record(bytes + TEST_RECORD_SIZE, 0, 8192, 2);
        lh_test_require(test,
                        !cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 2, &count));
        lh_test_require(test, count == 0);
    }
    else if (!strcmp(selected, "wide"))
    {
        record(bytes, UINT64_C(0x100000000), 4096, CNOR_MULTIBOOT_MEMORY_AVAILABLE);
        lh_test_require(test,
                        cnor_multiboot_memory_decode(bytes, TEST_RECORD_SIZE, ranges, 2, &count));
        lh_test_require(test, count == 1 && ranges[0].base == UINT64_C(0x100000000));
    }
    else if (!strcmp(selected, "short"))
    {
        write_fixture(bytes, CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN - 1, sizeof(lh_u32_t));
        lh_test_require(test,
                        !cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 2, &count));
        lh_test_require(test, count == 0);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief The address counts only together with its flag.
 * @param[in,out] test Running test.
 */
static void
test_command(lh_test_t *test)
{
    lh_u8_t information[CNOR_MULTIBOOT_COMMAND_OFFSET + sizeof(lh_u32_t)] = {0};
    information[CNOR_MULTIBOOT_COMMAND_OFFSET] = 0x34;
    information[CNOR_MULTIBOOT_COMMAND_OFFSET + 1u] = 0x12;
    lh_test_check_eq(test, cnor_multiboot_command(information), 0);
    information[CNOR_MULTIBOOT_FLAGS_OFFSET] = CNOR_MULTIBOOT_COMMAND_FLAG;
    lh_test_check_eq(test, cnor_multiboot_command(information), 0x1234);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("multiboot", "sorted", run_case),
    lh_test_entry_initializer("multiboot", "truncated", run_case),
    lh_test_entry_initializer("multiboot", "capacity", run_case),
    lh_test_entry_initializer("multiboot", "overlap", run_case),
    lh_test_entry_initializer("multiboot", "wide", run_case),
    lh_test_entry_initializer("multiboot", "short", run_case),
    lh_test_entry_initializer("multiboot", "command", test_command),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
