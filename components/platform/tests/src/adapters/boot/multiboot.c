/**
 * @file
 * @brief Hosted tests of the Multiboot memory adapter.
 */
#include "adapters/boot/multiboot/memory.h"
#include "adapters/boot/multiboot/layout.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Test assertion.
 * @param[in] condition Expression which must be true.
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
write_fixture(uint8_t *data, uint64_t value, size_t size)
{
    for (size_t i = 0; i < size; ++i)
    {
        data[i] = (uint8_t)(value >> (i * CNOR_MULTIBOOT_OCTET_BITS));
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
record(uint8_t *data, uint64_t base, uint64_t length, uint32_t kind)
{
    write_fixture(data, CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN, sizeof(uint32_t));
    write_fixture(data + CNOR_MULTIBOOT_ENTRY_BASE_OFFSET, base, sizeof(base));
    write_fixture(data + CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET, length, sizeof(length));
    write_fixture(data + CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET, kind, sizeof(kind));
}

/**
 * @brief Select and run a test.
 * @param[in] argc Argument count.
 * @param[in] argv Test name argument.
 * @return Zero on success, nonzero if a check fails or the test is unknown.
 */
int
main(int argc, char **argv)
{
    uint8_t bytes[TEST_RECORD_SIZE * 2u];
    cnor_memory_range_t ranges[2];
    size_t count = 0;
    CHECK(argc == 2);
    record(bytes, 4096, 4096, CNOR_MULTIBOOT_MEMORY_AVAILABLE);
    record(bytes + TEST_RECORD_SIZE, 0, 4096, 2);
    if (!strcmp(argv[1], "sorted"))
    {
        CHECK(cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 2, &count));
        CHECK(count == 2 && ranges[0].base == 0 && ranges[0].kind == CNOR_MEMORY_RESERVED);
        CHECK(ranges[1].base == 4096 && ranges[1].kind == CNOR_MEMORY_AVAILABLE);
    }
    else if (!strcmp(argv[1], "truncated"))
    {
        CHECK(!cnor_multiboot_memory_decode(bytes, sizeof(bytes) - 1, ranges, 2, &count));
        CHECK(count == 0);
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        CHECK(!cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 1, &count));
        CHECK(count == 0);
    }
    else if (!strcmp(argv[1], "overlap"))
    {
        record(bytes + TEST_RECORD_SIZE, 0, 8192, 2);
        CHECK(!cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 2, &count));
        CHECK(count == 0);
    }
    else if (!strcmp(argv[1], "wide"))
    {
        record(bytes, UINT64_C(0x100000000), 4096, CNOR_MULTIBOOT_MEMORY_AVAILABLE);
        CHECK(cnor_multiboot_memory_decode(bytes, TEST_RECORD_SIZE, ranges, 2, &count));
        CHECK(count == 1 && ranges[0].base == UINT64_C(0x100000000));
    }
    else if (!strcmp(argv[1], "short"))
    {
        write_fixture(bytes, CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN - 1, sizeof(uint32_t));
        CHECK(!cnor_multiboot_memory_decode(bytes, sizeof(bytes), ranges, 2, &count));
        CHECK(count == 0);
    }
    else
    {
        return 2;
    }
    return 0;
}
