/**
 * @file
 * @brief Hosted contract verification.
 *
 * Exercises the portable C mechanisms, not a hardware boot.
 */

#include "cnor/kernel.h"
#include "cnor/boot.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Recorded activation and shutdown event sequence.
 */
static unsigned events[16];
/**
 * @brief Number of recorded events.
 */
static lh_usize_t event_count;

/**
 * @brief Independent test callback state.
 */
struct state
{
    /**
     * @brief Test module identifier.
     */
    unsigned id;
    /**
     * @brief Whether activation should fail.
     */
    int fail;
};

/**
 * @brief Record a successful test start.
 * @param[in,out] ctx Test module state.
 * @param[in] boot Boot handoff.
 * @return CNOR_OK or CNOR_START_FAILED for the injected failure.
 */
static cnor_status_t
start(void *ctx, const cnor_boot_info_t *boot)
{
    struct state *state = ctx;
    if (!boot || state->fail)
    {
        return CNOR_START_FAILED;
    }
    events[event_count++] = state->id;
    return CNOR_OK;
}

/**
 * @brief Record a test shutdown.
 * @param[in,out] ctx Test module state.
 */
static void
stop(void *ctx)
{
    struct state *state = ctx;
    events[event_count++] = 100u + state->id;
}

/**
 * @brief Dispatch a named hosted contract test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    memset(events, 0, sizeof(events));
    event_count = 0;
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, NULL};
    const cnor_module_t *storage[3] = {NULL};
    cnor_module_session_t session = {storage, 3, 0};
    struct state sa = {1, 0}, sb = {2, 0};
    lh_u32_t req_a = 1, req_b = 2, req_missing = 3;
    cnor_module_t a = {CNOR_MODULE_VERSION, 1, NULL, 0, start, stop, &sa};
    cnor_module_t b = {CNOR_MODULE_VERSION, 2, &req_a, 1, start, stop, &sb};
    const cnor_module_t *modules[] = {&b, &a};
    if (!strcmp(selected, "headless"))
    {
        lh_test_require(test, cnor_kernel_enter(&boot, &session, NULL, 0) == CNOR_OK);
        lh_test_require(test, session.count == 0);
    }
    else if (!strcmp(selected, "boot_invalid"))
    {
        memory.base = UINT64_MAX - 2;
        lh_test_require(test, !cnor_boot_validate(&boot));
        lh_test_require(test, cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_INVALID);
        lh_test_require(test, event_count == 0);
    }
    else if (!strcmp(selected, "framebuffer"))
    {
        cnor_framebuffer_t fb = {0x400000, 800u * 600u * 4u, 800, 600, 3200, CNOR_PIXEL_RGBX8888};
        boot.framebuffer = &fb;
        lh_test_require(test, cnor_boot_validate(&boot));
        --fb.stride;
        lh_test_require(test, !cnor_boot_validate(&boot));
    }
    else if (!strcmp(selected, "order"))
    {
        lh_test_require(test, cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_OK);
        lh_test_require(test, event_count == 2 && events[0] == 1 && events[1] == 2);
        cnor_modules_stop(&session);
        lh_test_require(test,
                        event_count == 4 && events[2] == 102 && events[3] == 101 && !session.count);
    }
    else if (!strcmp(selected, "missing"))
    {
        b.
            requires
        = &req_missing;
        lh_test_require(test, cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DEPENDENCY);
        lh_test_require(test, event_count == 0);
    }
    else if (!strcmp(selected, "cycle"))
    {
        a.
            requires
        = &req_b;
        a.requires_count = 1;
        lh_test_require(test, cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DEPENDENCY);
        lh_test_require(test, !session.count && event_count == 0);
    }
    else if (!strcmp(selected, "duplicate"))
    {
        b.id = 1;
        lh_test_require(test, cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DUPLICATE);
    }
    else if (!strcmp(selected, "failure"))
    {
        sb.fail = 1;
        lh_test_require(test, cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_START_FAILED);
        lh_test_require(test,
                        !session.count && event_count == 2 && events[0] == 1 && events[1] == 101);
    }
    else if (!strcmp(selected, "capacity"))
    {
        session.capacity = 1;
        lh_test_require(test, cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_CAPACITY);
        lh_test_require(test, event_count == 0);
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
    lh_test_entry_initializer("contracts", "headless", run_case),
    lh_test_entry_initializer("contracts", "boot_invalid", run_case),
    lh_test_entry_initializer("contracts", "framebuffer", run_case),
    lh_test_entry_initializer("contracts", "order", run_case),
    lh_test_entry_initializer("contracts", "missing", run_case),
    lh_test_entry_initializer("contracts", "cycle", run_case),
    lh_test_entry_initializer("contracts", "duplicate", run_case),
    lh_test_entry_initializer("contracts", "failure", run_case),
    lh_test_entry_initializer("contracts", "capacity", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
