/**
 * @file
 * @brief Hosted contract verification.
 *
 * Exercises the portable C mechanisms, not a hardware boot.
 */

#include "cnor/kernel.h"
#include "cnor/boot.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Return a failing test result when an assertion is false.
 * @param[in] x Expression to check.
 */
#ifndef CHECK
#    define CHECK(x)                                                                               \
        do                                                                                         \
        {                                                                                          \
            if (!(x))                                                                              \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #x);                                    \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Recorded activation and shutdown event sequence.
 */
static unsigned events[16];
/**
 * @brief Number of recorded events.
 */
static size_t event_count;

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
 * @param[in] argc Argument count.
 * @param[in] argv Argument array containing a test name.
 * @return Zero on success, nonzero on unknown or failed test.
 */
int
main(int argc, char **argv)
{
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, NULL};
    const cnor_module_t *storage[3] = {NULL};
    cnor_module_session_t session = {storage, 3, 0};
    struct state sa = {1, 0}, sb = {2, 0};
    uint32_t req_a = 1, req_b = 2, req_missing = 3;
    cnor_module_t a = {CNOR_MODULE_VERSION, 1, NULL, 0, start, stop, &sa};
    cnor_module_t b = {CNOR_MODULE_VERSION, 2, &req_a, 1, start, stop, &sb};
    const cnor_module_t *modules[] = {&b, &a};
    CHECK(argc == 2);
    if (!strcmp(argv[1], "headless"))
    {
        CHECK(cnor_kernel_enter(&boot, &session, NULL, 0) == CNOR_OK);
        CHECK(session.count == 0);
    }
    else if (!strcmp(argv[1], "boot_invalid"))
    {
        memory.base = UINT64_MAX - 2;
        CHECK(!cnor_boot_validate(&boot));
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_INVALID);
        CHECK(event_count == 0);
    }
    else if (!strcmp(argv[1], "framebuffer"))
    {
        cnor_framebuffer_t fb = {0x400000, 800u * 600u * 4u,      800, 600,
                                 3200,     LH_DRAW_PIXEL_RGBX8888};
        boot.framebuffer = &fb;
        CHECK(cnor_boot_validate(&boot));
        --fb.stride;
        CHECK(!cnor_boot_validate(&boot));
    }
    else if (!strcmp(argv[1], "order"))
    {
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_OK);
        CHECK(event_count == 2 && events[0] == 1 && events[1] == 2);
        cnor_modules_stop(&session);
        CHECK(event_count == 4 && events[2] == 102 && events[3] == 101 && !session.count);
    }
    else if (!strcmp(argv[1], "missing"))
    {
        b.
            requires
        = &req_missing;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DEPENDENCY);
        CHECK(event_count == 0);
    }
    else if (!strcmp(argv[1], "cycle"))
    {
        a.
            requires
        = &req_b;
        a.requires_count = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DEPENDENCY);
        CHECK(!session.count && event_count == 0);
    }
    else if (!strcmp(argv[1], "duplicate"))
    {
        b.id = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DUPLICATE);
    }
    else if (!strcmp(argv[1], "failure"))
    {
        sb.fail = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_START_FAILED);
        CHECK(!session.count && event_count == 2 && events[0] == 1 && events[1] == 101);
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        session.capacity = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_CAPACITY);
        CHECK(event_count == 0);
    }
    else
    {
        return 2;
    }
    return 0;
}
