/**
 * @file
 * @brief Check the shared complete image source boundary.
 */
#include "cnor/load/source.h"
#include "cnor/test/list.h"
#include "lh/core/null.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>

/**
 * @brief Test source outcome and observable callback count.
 */
struct fixture
{
    /**
     * @brief Reported count.
     */
    lh_usize_t count;
    /**
     * @brief Number of callback invocations.
     */
    lh_usize_t calls;
    /**
     * @brief Callback result.
     */
    lh_bool_t ok;
};

/**
 * @brief Report a controlled source result.
 * @param[in,out] context Fixture state.
 * @param[in] locator Source name.
 * @param[out] bytes Writable bytes.
 * @param[in] capacity Available byte count.
 * @param[out] size Source-reported count.
 * @return Configured success flag.
 */
static lh_bool_t
read_source(void *context, const char *locator, lh_u8_t *bytes, lh_usize_t capacity,
            lh_usize_t *size)
{
    struct fixture *fixture = context;
    ++fixture->calls;
    if (*locator && capacity)
    {
        bytes[0] = 42;
    }
    *size = fixture->count;
    return fixture->ok;
}

/**
 * @brief Successful bounded read forwards the count and payload.
 * @param[in,out] test Running test.
 */
static void
test_complete(lh_test_t *test)
{
    struct fixture fixture = {1, 0, lh_bool_true};
    cnor_load_source_t source = {read_source, &fixture};
    lh_u8_t bytes[2] = {0};
    lh_usize_t size = 0;
    lh_test_require(test, cnor_load_source_read(&source, "image", bytes, sizeof(bytes), &size));
    lh_test_require(test, size == 1 && bytes[0] == 42 && fixture.calls == 1);
}

/**
 * @brief Invalid arguments are rejected before invoking the callback.
 * @param[in,out] test Running test.
 */
static void
test_arguments(lh_test_t *test)
{
    struct fixture fixture = {1, 0, lh_bool_true};
    cnor_load_source_t source = {read_source, &fixture};
    cnor_load_source_t absent = {0};
    lh_u8_t bytes[2] = {0};
    lh_usize_t size = 99;
    lh_test_require(test, !cnor_load_source_read(lh_null, "image", bytes, 2, &size));
    lh_test_require(test, !cnor_load_source_read(&absent, "image", bytes, 2, &size));
    lh_test_require(test, !cnor_load_source_read(&source, lh_null, bytes, 2, &size));
    lh_test_require(test, !cnor_load_source_read(&source, "", bytes, 2, &size));
    lh_test_require(test, !cnor_load_source_read(&source, "image", lh_null, 2, &size));
    lh_test_require(test, !cnor_load_source_read(&source, "image", bytes, 0, &size));
    lh_test_require(test, !cnor_load_source_read(&source, "image", bytes, 2, lh_null));
    lh_test_require(test, size == 99 && fixture.calls == 0);
}

/**
 * @brief Failed or malformed callback results never publish a byte count.
 * @param[in,out] test Running test.
 */
static void
test_failed(lh_test_t *test)
{
    struct fixture fixture = {1, 0, lh_bool_false};
    cnor_load_source_t source = {read_source, &fixture};
    lh_u8_t bytes[2] = {0};
    lh_usize_t size = 99;
    lh_test_require(test, !cnor_load_source_read(&source, "image", bytes, 2, &size) && size == 99);
    fixture.ok = lh_bool_true;
    fixture.count = 0;
    lh_test_require(test, !cnor_load_source_read(&source, "image", bytes, 2, &size) && size == 99);
    fixture.count = 3;
    lh_test_require(test, !cnor_load_source_read(&source, "image", bytes, 2, &size) && size == 99);
    lh_test_require(test, fixture.calls == 3);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("load.source", "complete", test_complete),
    lh_test_entry_initializer("load.source", "arguments", test_arguments),
    lh_test_entry_initializer("load.source", "failed", test_failed),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
