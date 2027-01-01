/**
 * @file
 * @brief Hosted code-arena policy and rollback tests.
 */
#include "cnor/module/arena.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Mock permission transitions with atomic injected failures.
 */
struct peer
{
    /**
     * @brief Whether the backend is currently sealed.
     */
    lh_bool_t sealed;
    /**
     * @brief Inject a failed seal.
     */
    lh_bool_t fail_seal;
    /**
     * @brief Inject a failed transition to writable.
     */
    lh_bool_t fail_write;
    /**
     * @brief Number of transition attempts.
     */
    unsigned transitions;
    /**
     * @brief Number of synchronization calls.
     */
    unsigned syncs;
};
/**
 * @brief Alias for one backend peer.
 */
typedef struct peer peer_t;

/**
 * @brief Change mock protection, or leave unchanged on injected failure.
 * @param[in,out] context Peer state.
 * @param[in] sealed Desired sealed mode.
 * @return true on successful transition.
 */
static lh_bool_t
protect(void *context, lh_bool_t sealed)
{
    peer_t *peer = context;
    ++peer->transitions;
    if (sealed ? peer->fail_seal : peer->fail_write)
    {
        return false;
    }
    peer->sealed = sealed;
    return true;
}

/**
 * @brief Record native synchronization.
 * @param[in,out] context Peer state.
 */
static void
sync(void *context)
{
    ++((peer_t *)context)->syncs;
}

/**
 * @brief Verify a completely cleared arena.
 * @param[in] bytes Readable arena bytes.
 * @param[in] size Number of bytes.
 * @return true if entirely zero.
 */
static lh_bool_t
empty(const lh_u8_t *bytes, lh_usize_t size)
{
    for (lh_usize_t i = 0; i < size; ++i)
    {
        if (bytes[i])
        {
            return false;
        }
    }
    return true;
}

/**
 * @brief Run selected protection lifecycle test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t memory[16], code[4] = {1, 2, 3, 4};
    memset(memory, 0x55, sizeof(memory));
    peer_t peer = {0};
    cnor_module_arena_t arena = {0};
    cnor_module_arena_backend_t backend = {CNOR_MODULE_CODE_READ_ONLY, protect, sync, &peer};
    if (!strcmp(selected, "strength"))
    {
        lh_test_require(test, !cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                                      CNOR_MODULE_CODE_WX));
        lh_test_require(test, !peer.transitions && memory[0] == 0x55);
        backend.policy = CNOR_MODULE_CODE_FLAT;
        lh_test_require(test, !cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                                      CNOR_MODULE_CODE_READ_ONLY));
        lh_test_require(test, !peer.transitions);
        lh_test_require(test, cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                                     CNOR_MODULE_CODE_FLAT));
        lh_test_require(test, cnor_module_arena_stage(&arena, code, sizeof(code)));
        lh_test_require(test, cnor_module_arena_release(&arena) && empty(memory, sizeof(memory)));
        return;
    }
    if (!strcmp(selected, "init_failure"))
    {
        peer.fail_write = true;
        lh_test_require(test, !cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                                      CNOR_MODULE_CODE_READ_ONLY));
        lh_test_require(test, !peer.syncs && memory[0] == 0x55);
        return;
    }
    backend.policy = CNOR_MODULE_CODE_WX;
    lh_test_require(test, cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                                 CNOR_MODULE_CODE_WX));
    lh_test_require(test, empty(memory, sizeof(memory)) && !arena.sealed && !peer.sealed &&
                              peer.syncs == 1);
    if (!strcmp(selected, "bounds"))
    {
        lh_test_require(test, !cnor_module_arena_stage(&arena, memory, 4));
        lh_test_require(test, !cnor_module_arena_stage(&arena, memory + 12, 4));
        lh_test_require(test, !cnor_module_arena_stage(&arena, NULL, 4));
        lh_test_require(test, !cnor_module_arena_stage(&arena, code, 0));
        lh_test_require(test, !cnor_module_arena_stage(&arena, code, sizeof(memory) + 1));
        lh_test_require(test,
                        peer.transitions == 1 && peer.syncs == 1 && empty(memory, sizeof(memory)));
        return;
    }
    if (!strcmp(selected, "seal_failure"))
    {
        peer.fail_seal = true;
        lh_test_require(test, !cnor_module_arena_stage(&arena, code, sizeof(code)));
        lh_test_require(test, !arena.sealed && !peer.sealed && empty(memory, sizeof(memory)) &&
                                  peer.syncs == 3);
        peer.fail_seal = false;
    }
    lh_test_require(test, cnor_module_arena_stage(&arena, code, sizeof(code)));
    lh_test_require(test, arena.sealed && peer.sealed && !memcmp(memory, code, sizeof(code)) &&
                              empty(memory + sizeof(code), sizeof(memory) - sizeof(code)));
    lh_test_require(test, !cnor_module_arena_stage(&arena, code, sizeof(code)));
    lh_test_require(test, !cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                                  CNOR_MODULE_CODE_WX));
    lh_test_require(test, arena.sealed && peer.sealed && !memcmp(memory, code, sizeof(code)));
    if (!strcmp(selected, "release_retry"))
    {
        peer.fail_write = true;
        lh_test_require(test, !cnor_module_arena_release(&arena));
        lh_test_require(test, arena.sealed && peer.sealed && !memcmp(memory, code, sizeof(code)));
        peer.fail_write = false;
    }
    lh_test_require(test, cnor_module_arena_release(&arena));
    lh_test_require(test, !arena.sealed && !peer.sealed && empty(memory, sizeof(memory)));
    lh_test_require(test, !cnor_module_arena_release(&arena));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module_arena", "strength", run_case),
    lh_test_entry_initializer("module_arena", "init_failure", run_case),
    lh_test_entry_initializer("module_arena", "bounds", run_case),
    lh_test_entry_initializer("module_arena", "seal_failure", run_case),
    lh_test_entry_initializer("module_arena", "lifecycle", run_case),
    lh_test_entry_initializer("module_arena", "release_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
