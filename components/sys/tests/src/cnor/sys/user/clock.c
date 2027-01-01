/**
 * @file
 * @brief Hosted tests of reading the wall clock from a process.
 */
#include "cnor/sys/user/clock.h"
#include "cnor/sys/user/clock/abi.h"
#include "cnor/sys/user/datetime/abi.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Fail at the assertion site.
 * @param[in] condition Test assertion.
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
 * @brief Size of one simulated page in bytes.
 */
#ifndef CNOR_TEST_PAGE
#    define CNOR_TEST_PAGE 4096u
#endif /* CNOR_TEST_PAGE */
/**
 * @brief First writable page of the process; a second one follows.
 */
#ifndef CNOR_TEST_DATA
#    define CNOR_TEST_DATA 0x1000u
#endif /* CNOR_TEST_DATA */
/**
 * @brief Read-only page of the process.
 */
#ifndef CNOR_TEST_RO
#    define CNOR_TEST_RO 0x3000u
#endif /* CNOR_TEST_RO */
/**
 * @brief Mapped user page that belongs to another process.
 */
#ifndef CNOR_TEST_FOREIGN
#    define CNOR_TEST_FOREIGN 0x4000u
#endif /* CNOR_TEST_FOREIGN */

/**
 * @brief Simulated memory of the process.
 */
static uint8_t bytes[CNOR_TEST_PAGE * 3u];

/**
 * @brief Look up immutable test translations, including the foreign page.
 * @param[in] context Unused.
 * @param[in] address Requested page base.
 * @param[out] mapping Resolved mapping.
 * @return true for the configured range.
 */
static lh_bool_t
lookup(void *context, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    (void)context;
    if (address < CNOR_TEST_DATA || address > CNOR_TEST_FOREIGN || address % CNOR_TEST_PAGE)
    {
        return false;
    }
    mapping->physical = address + 0x8000u;
    mapping->user = true;
    mapping->writable = address != CNOR_TEST_RO;
    return true;
}

/**
 * @brief Reject unused map operations.
 * @param[in,out] context Unused.
 * @param[in] address Virtual base.
 * @param[in] physical Physical base.
 * @param[in] writable Write permission.
 * @param[in] user User visibility.
 * @return false, no mapping made.
 */
static lh_bool_t
map(void *context, lh_u64_t address, lh_u64_t physical, lh_bool_t writable, lh_bool_t user)
{
    (void)context;
    (void)address;
    (void)physical;
    (void)writable;
    (void)user;
    return false;
}

/**
 * @brief Reject unused unmap operations.
 * @param[in,out] context Unused.
 * @param[in] address Virtual base.
 * @return false.
 */
static lh_bool_t
unmap(void *context, lh_u64_t address)
{
    (void)context;
    (void)address;
    return false;
}

/**
 * @brief Copy kernel bytes into the simulated writable memory.
 * @param[in,out] context Unused.
 * @param[in] address Checked user address.
 * @param[in] data Kernel source.
 * @param[in] size Checked byte count.
 * @return true inside the writable pages.
 */
static lh_bool_t
write_user(void *context, uint32_t address, const uint8_t *data, size_t size)
{
    (void)context;
    if (address < CNOR_TEST_DATA || address >= CNOR_TEST_RO || size > CNOR_TEST_RO - address)
    {
        return false;
    }
    memcpy(bytes + address - CNOR_TEST_DATA, data, size);
    return true;
}

/**
 * @brief Number of clock readings.
 */
static unsigned readings;

/**
 * @brief Answer with a fixed time.
 * @param[in] context Pointer to a flag, false for a stopped clock.
 * @param[out] now Fixed time.
 * @return Value of the flag.
 */
static lh_bool_t
read_clock(void *context, lh_datetime_t *now)
{
    const lh_datetime_t fixed = {{2026, 3, 4}, {5, 6, 8}};
    const bool *running = context;
    ++readings;
    if (*running)
    {
        *now = fixed;
    }
    return *running;
}

/**
 * @brief Run the selected case.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the case.
 * @return Zero on success, one on a failed check, two for an unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    const char *name = argv[1];
    cnor_virtual_backend_t backend = {map, unmap, lookup, NULL};
    cnor_virtual_t space;
    CHECK(cnor_virtual_init(&space, CNOR_TEST_PAGE, &backend));
    cnor_process_page_t owned[] = {
        {0x1000, 0x9000, true}, {0x2000, 0xa000, true}, {0x3000, 0xb000, true}};
    cnor_process_pages_t pages = {0};
    pages.space = &space;
    pages.slots = owned;
    pages.count = sizeof(owned) / sizeof(owned[0]);
    pages.page_bytes = CNOR_TEST_PAGE;
    cnor_user_memory_access_t access = {&pages, NULL, write_user, NULL};
    bool running = true;
    cnor_fs_clock_t clock = {read_clock, &running};
    cnor_sys_user_clock_t binding;
    cnor_syscall_request_t request = {CNOR_SYS_USER_CLOCK_NOW, CNOR_TEST_DATA + 0xffcu, 0};
    CHECK(cnor_sys_user_clock_init(&binding, &clock, &access));
    if (!strcmp(name, "now"))
    {
        /* The record lies across two pages of the process. */
        static const uint8_t packed[] = {0xea, 0x07, 3, 4, 5, 6, 8, 0};
        memset(bytes, 0x5a, sizeof(bytes));
        cnor_syscall_result_t result = cnor_sys_user_clock_call(&binding, &request);
        CHECK(result.status == CNOR_SYSCALL_OK && result.action == CNOR_SYSCALL_RETURN);
        CHECK(!result.value && !memcmp(bytes + 0xffcu, packed, sizeof(packed)));
        CHECK(bytes[0xffbu] == 0x5a && bytes[0x1004u] == 0x5a && readings == 1u);
    }
    else if (!strcmp(name, "refuse"))
    {
        static const uint32_t wrong[] = {0, CNOR_TEST_RO, CNOR_TEST_RO - 7u, CNOR_TEST_FOREIGN,
                                         UINT32_MAX};
        for (size_t i = 0; i < sizeof(wrong) / sizeof(wrong[0]); ++i)
        {
            request.first = wrong[i];
            CHECK(cnor_sys_user_clock_call(&binding, &request).status == CNOR_SYSCALL_DENIED);
        }
        request.first = CNOR_TEST_DATA;
        request.second = 1u;
        CHECK(cnor_sys_user_clock_call(&binding, &request).status == CNOR_SYSCALL_DENIED);
        request.second = 0;
        CHECK(!readings);
        running = false;
        CHECK(cnor_sys_user_clock_call(&binding, &request).status == CNOR_SYSCALL_UNAVAILABLE);
        /* Without a clock the process has no permission for it. */
        CHECK(cnor_sys_user_clock_init(&binding, NULL, &access));
        CHECK(cnor_sys_user_clock_call(&binding, &request).status == CNOR_SYSCALL_DENIED);
        for (size_t i = 0; i < sizeof(bytes); ++i)
        {
            CHECK(!bytes[i]);
        }
    }
    else if (!strcmp(name, "invalid"))
    {
        cnor_fs_clock_t empty = {NULL, NULL};
        cnor_user_memory_access_t blind = {&pages, NULL, NULL, NULL};
        CHECK(!cnor_sys_user_clock_init(NULL, &clock, &access));
        CHECK(!cnor_sys_user_clock_init(&binding, &empty, &access));
        CHECK(!cnor_sys_user_clock_init(&binding, &clock, NULL));
        CHECK(!cnor_sys_user_clock_init(&binding, &clock, &blind));
        request.number = CNOR_SYS_USER_CLOCK_NOW + 1u;
        CHECK(cnor_sys_user_clock_call(&binding, &request).status == CNOR_SYSCALL_UNSUPPORTED);
        CHECK(cnor_sys_user_clock_call(&binding, NULL).status == CNOR_SYSCALL_DENIED);
        CHECK(cnor_sys_user_clock_call(NULL, &request).status == CNOR_SYSCALL_DENIED);
    }
    else
    {
        return 2;
    }
    return 0;
}
