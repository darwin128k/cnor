/**
 * @file
 * @brief Hosted NOR bounds, transfer and provider failure tests.
 */
#include "cnor/dev/flash/nor.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Fail the current test if an assertion fails.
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
 * @brief Record callback invocations and inject a transfer failure.
 */
struct fixture
{
    /**
     * @brief Number of provider calls.
     */
    unsigned calls;
    /**
     * @brief Last offset delivered to the provider.
     */
    lh_u64_t offset;
    /**
     * @brief Inject a failed transfer.
     */
    lh_bool_t fail;
};

/**
 * @brief Generate bytes and record the requested interval.
 * @param[in,out] context Fixture state.
 * @param[in] offset Requested offset.
 * @param[out] data Writable bytes.
 * @param[in] size Requested size.
 * @return true unless a failure is injected.
 */
static lh_bool_t
read_fixture(void *context, lh_u64_t offset, lh_u8_t *data, lh_usize_t size)
{
    struct fixture *f = context;
    ++f->calls;
    f->offset = offset;
    for (lh_usize_t i = 0; i < size; ++i)
    {
        data[i] = (uint8_t)(offset + i);
    }
    return !f->fail;
}

/**
 * @brief Execute an independent NOR contract test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown test.
 */
int
main(int argc, char **argv)
{
    struct fixture f = {0, 0, lh_bool_false};
    cnor_dev_flash_nor_t nor = {UINT64_MAX, read_fixture, &f};
    uint8_t bytes[4] = {0xa5, 0xa5, 0xa5, 0xa5};
    CHECK(argc == 2);
    if (!strcmp(argv[1], "read"))
    {
        CHECK(cnor_dev_flash_nor_read(&nor, UINT64_MAX - 2, bytes + 1, 2));
        CHECK(f.calls == 1 && f.offset == UINT64_MAX - 2);
        CHECK(bytes[0] == 0xa5 && bytes[1] == 0xfd && bytes[2] == 0xfe && bytes[3] == 0xa5);
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        CHECK(!cnor_dev_flash_nor_read(&nor, UINT64_MAX - 1, bytes, 2));
        CHECK(!cnor_dev_flash_nor_read(&nor, UINT64_MAX, bytes, 1));
        CHECK(cnor_dev_flash_nor_read(&nor, UINT64_MAX, NULL, 0));
        CHECK(!cnor_dev_flash_nor_read(&nor, 0, NULL, 1));
        nor.capacity = 4;
        CHECK(!cnor_dev_flash_nor_read(&nor, 5, NULL, 0));
        CHECK(f.calls == 0 && bytes[0] == 0xa5);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_dev_flash_nor_read(NULL, 0, bytes, 1));
        nor.capacity = 0;
        CHECK(!cnor_dev_flash_nor_read(&nor, 0, bytes, 1));
        nor.capacity = 4;
        nor.read = NULL;
        CHECK(!cnor_dev_flash_nor_read(&nor, 0, bytes, 1));
        CHECK(f.calls == 0);
    }
    else if (!strcmp(argv[1], "failure"))
    {
        f.fail = lh_bool_true;
        CHECK(!cnor_dev_flash_nor_read(&nor, 9, bytes, 1));
        CHECK(f.calls == 1 && bytes[0] == 9);
    }
    else
    {
        return 2;
    }
    return 0;
}
