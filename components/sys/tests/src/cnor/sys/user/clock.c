/**
 * @file
 * @brief Hosted tests of reading the wall clock from a process.
 */
#include "cnor/sys/user/clock.h"
#include "cnor/sys/user/clock/abi.h"
#include "cnor/sys/user/datetime/abi.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
static lh_u8_t bytes[CNOR_TEST_PAGE * 3u];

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
write_user(void *context, lh_u32_t address, const lh_u8_t *data, lh_usize_t size)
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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    memset(bytes, 0, sizeof(bytes));
    readings = 0;
    cnor_virtual_backend_t backend = {map, unmap, lookup, NULL};
    cnor_virtual_t space;
    lh_test_require(test, cnor_virtual_init(&space, CNOR_TEST_PAGE, &backend));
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
    lh_test_require(test, cnor_sys_user_clock_init(&binding, &clock, &access));
    if (!strcmp(selected, "now"))
    {
        /* The record lies across two pages of the process. */
        static const lh_u8_t packed[] = {0xea, 0x07, 3, 4, 5, 6, 8, 0};
        memset(bytes, 0x5a, sizeof(bytes));
        cnor_syscall_result_t result = cnor_sys_user_clock_call(&binding, &request);
        lh_test_require(test,
                        result.status == CNOR_SYSCALL_OK && result.action == CNOR_SYSCALL_RETURN);
        lh_test_require(test, !result.value && !memcmp(bytes + 0xffcu, packed, sizeof(packed)));
        lh_test_require(test, bytes[0xffbu] == 0x5a && bytes[0x1004u] == 0x5a && readings == 1u);
    }
    else if (!strcmp(selected, "refuse"))
    {
        static const lh_u32_t wrong[] = {0, CNOR_TEST_RO, CNOR_TEST_RO - 7u, CNOR_TEST_FOREIGN,
                                         UINT32_MAX};
        for (lh_usize_t i = 0; i < sizeof(wrong) / sizeof(wrong[0]); ++i)
        {
            request.first = wrong[i];
            lh_test_require(test, cnor_sys_user_clock_call(&binding, &request).status ==
                                      CNOR_SYSCALL_DENIED);
        }
        request.first = CNOR_TEST_DATA;
        request.second = 1u;
        lh_test_require(test,
                        cnor_sys_user_clock_call(&binding, &request).status == CNOR_SYSCALL_DENIED);
        request.second = 0;
        lh_test_require(test, !readings);
        running = false;
        lh_test_require(test, cnor_sys_user_clock_call(&binding, &request).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        /* Without a clock the process has no permission for it. */
        lh_test_require(test, cnor_sys_user_clock_init(&binding, NULL, &access));
        lh_test_require(test,
                        cnor_sys_user_clock_call(&binding, &request).status == CNOR_SYSCALL_DENIED);
        for (lh_usize_t i = 0; i < sizeof(bytes); ++i)
        {
            lh_test_require(test, !bytes[i]);
        }
    }
    else if (!strcmp(selected, "invalid"))
    {
        cnor_fs_clock_t empty = {NULL, NULL};
        cnor_user_memory_access_t blind = {&pages, NULL, NULL, NULL};
        lh_test_require(test, !cnor_sys_user_clock_init(NULL, &clock, &access));
        lh_test_require(test, !cnor_sys_user_clock_init(&binding, &empty, &access));
        lh_test_require(test, !cnor_sys_user_clock_init(&binding, &clock, NULL));
        lh_test_require(test, !cnor_sys_user_clock_init(&binding, &clock, &blind));
        request.number = CNOR_SYS_USER_CLOCK_NOW + 1u;
        lh_test_require(test, cnor_sys_user_clock_call(&binding, &request).status ==
                                  CNOR_SYSCALL_UNSUPPORTED);
        lh_test_require(test,
                        cnor_sys_user_clock_call(&binding, NULL).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        cnor_sys_user_clock_call(NULL, &request).status == CNOR_SYSCALL_DENIED);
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
    lh_test_entry_initializer("sys.user_clock", "now", run_case),
    lh_test_entry_initializer("sys.user_clock", "refuse", run_case),
    lh_test_entry_initializer("sys.user_clock", "invalid", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
