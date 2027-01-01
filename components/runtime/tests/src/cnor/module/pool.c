/**
 * @file
 * @brief Hosted independent arena reservations and rollback tests.
 */
#include "cnor/module/arena/pool.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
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
 * @brief Run selected independent reservation test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t memory[32], code_a[] = {1, 2, 3}, code_b[] = {4, 5, 6, 7};
    memset(memory, 0x55, sizeof(memory));
    peer_t peers[2] = {{0}, {0}};
    cnor_module_arena_backend_t backends[] = {
        {CNOR_MODULE_CODE_READ_ONLY, protect, sync, &peers[0]},
        {CNOR_MODULE_CODE_WX, protect, sync, &peers[1]}};
    cnor_module_arena_pool_slot_t slots[] = {{memory, 16, &backends[0], {0}, NULL},
                                             {memory + 16, 16, &backends[1], {0}, NULL}};
    cnor_module_arena_pool_t pool = {0};
    cnor_module_arena_pool_lease_t a = {0}, b = {0}, c = {0};
    if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_module_arena_pool_init(&pool, slots, 0));
        lh_test_require(test, !cnor_module_arena_pool_init(&pool, NULL, 2));
        lh_test_require(test, !cnor_module_arena_pool_init(&pool, slots, SIZE_MAX));
        slots[1].bytes = memory + 15;
        lh_test_require(test, !cnor_module_arena_pool_init(&pool, slots, 2));
        slots[1].bytes = memory + 16;
        slots[1].capacity = SIZE_MAX;
        lh_test_require(test, !cnor_module_arena_pool_init(&pool, slots, 2));
        slots[1].capacity = 16;
        slots[1].owner = &a;
        lh_test_require(test, !cnor_module_arena_pool_init(&pool, slots, 2));
        slots[1].owner = NULL;
        lh_test_require(test, !peers[0].transitions && !peers[1].transitions);
        lh_test_require(test, cnor_module_arena_pool_init(&pool, slots, 2));
        lh_test_require(test, !cnor_module_arena_pool_init(&pool, slots, 2));
        cnor_module_arena_pool_t copy = pool;
        lh_test_require(test, !cnor_module_arena_pool_acquire(&copy, &a, 1, CNOR_MODULE_CODE_FLAT));
        return;
    }
    lh_test_require(test, cnor_module_arena_pool_init(&pool, slots, 2));
    lh_test_require(test, !cnor_module_arena_pool_used(&pool));
    if (!strcmp(selected, "independent"))
    {
        lh_test_require(test,
                        cnor_module_arena_pool_acquire(&pool, &a, 3, CNOR_MODULE_CODE_READ_ONLY));
        lh_test_require(test, empty(memory, 16) && memory[16] == 0x55);
        lh_test_require(test, !cnor_module_arena_pool_address(&a));
        lh_test_require(test, cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        lh_test_require(test, cnor_module_arena_pool_address(&a) == memory && peers[0].sealed);
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &b, 4, CNOR_MODULE_CODE_WX));
        lh_test_require(test, cnor_module_arena_pool_stage(&b, code_b, sizeof(code_b)));
        lh_test_require(test, cnor_module_arena_pool_address(&b) == memory + 16 && peers[1].sealed);
        lh_test_require(test, cnor_module_arena_pool_used(&pool) == 2);
        lh_test_require(test, !cnor_module_arena_pool_acquire(&pool, &c, 1, CNOR_MODULE_CODE_FLAT));
        lh_test_require(test, cnor_module_arena_pool_release(&a) && empty(memory, 16));
        lh_test_require(test, peers[1].sealed && !memcmp(memory + 16, code_b, sizeof(code_b)));
        lh_test_require(test, cnor_module_arena_pool_used(&pool) == 1);
        lh_test_require(test,
                        cnor_module_arena_pool_acquire(&pool, &c, 3, CNOR_MODULE_CODE_READ_ONLY));
        lh_test_require(test, cnor_module_arena_pool_stage(&c, code_a, sizeof(code_a)));
        lh_test_require(test, cnor_module_arena_pool_address(&c) == memory);
        lh_test_require(test,
                        cnor_module_arena_pool_release(&c) && cnor_module_arena_pool_release(&b));
        lh_test_require(test, empty(memory, sizeof(memory)));
    }
    else if (!strcmp(selected, "policy"))
    {
        lh_test_require(test,
                        !cnor_module_arena_pool_acquire(&pool, &a, 17, CNOR_MODULE_CODE_READ_ONLY));
        lh_test_require(test,
                        !cnor_module_arena_pool_acquire(&pool, &a, 0, CNOR_MODULE_CODE_READ_ONLY));
        lh_test_require(
            test, !cnor_module_arena_pool_acquire(&pool, &a, 1, (cnor_module_code_policy_t)99));
        lh_test_require(test, !peers[0].transitions && !peers[1].transitions);
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_WX));
        lh_test_require(test, a.index == 1 && !peers[0].transitions);
        lh_test_require(test, !cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_WX));
        lh_test_require(test, cnor_module_arena_pool_release(&a));
    }
    else if (!strcmp(selected, "identity"))
    {
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        lh_test_require(test, !cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        cnor_module_arena_pool_lease_t copy = a;
        lh_test_require(test, !cnor_module_arena_pool_stage(&copy, code_a, sizeof(code_a)));
        lh_test_require(test, !cnor_module_arena_pool_release(&copy));
        lh_test_require(test, cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        lh_test_require(test, !cnor_module_arena_pool_address(&copy));
        lh_test_require(test, !cnor_module_arena_pool_stage(&a, code_b, sizeof(code_b)));
        lh_test_require(test, cnor_module_arena_pool_release(&a));
        lh_test_require(test, !cnor_module_arena_pool_release(&a));
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_FLAT));
        lh_test_require(test, !cnor_module_arena_pool_release(&copy) &&
                                  cnor_module_arena_pool_release(&b));
    }
    else if (!strcmp(selected, "init_failure"))
    {
        peers[0].fail_write = true;
        lh_test_require(test, !cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        lh_test_require(test, !a.pool && !cnor_module_arena_pool_used(&pool));
        lh_test_require(test,
                        peers[0].transitions == 1 && !peers[1].transitions && memory[0] == 0x55);
        peers[0].fail_write = false;
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        lh_test_require(test, cnor_module_arena_pool_release(&a));
    }
    else if (!strcmp(selected, "stage_failure"))
    {
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        peers[0].fail_seal = true;
        lh_test_require(test, !cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        lh_test_require(test, empty(memory, 16) && !cnor_module_arena_pool_address(&a));
        lh_test_require(test, cnor_module_arena_pool_used(&pool) == 1);
        lh_test_require(test, cnor_module_arena_pool_release(&a));
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_FLAT));
        peers[0].fail_seal = false;
        lh_test_require(test, cnor_module_arena_pool_stage(&b, code_a, sizeof(code_a)));
        lh_test_require(test, cnor_module_arena_pool_release(&b));
    }
    else if (!strcmp(selected, "release_retry"))
    {
        lh_test_require(test,
                        cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_READ_ONLY));
        lh_test_require(test, cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        lh_test_require(test, cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_WX));
        lh_test_require(test, cnor_module_arena_pool_stage(&b, code_b, sizeof(code_b)));
        peers[0].fail_write = true;
        lh_test_require(test, !cnor_module_arena_pool_release(&a) && peers[0].sealed &&
                                  cnor_module_arena_pool_address(&a) == memory);
        lh_test_require(test, !memcmp(memory, code_a, sizeof(code_a)));
        lh_test_require(test, !cnor_module_arena_pool_acquire(&pool, &c, 1, CNOR_MODULE_CODE_FLAT));
        lh_test_require(test, cnor_module_arena_pool_used(&pool) == 2);
        peers[0].fail_write = false;
        lh_test_require(test, cnor_module_arena_pool_release(&a) && empty(memory, 16));
        lh_test_require(test, peers[1].sealed && !memcmp(memory + 16, code_b, sizeof(code_b)));
        lh_test_require(test, cnor_module_arena_pool_release(&b) && empty(memory, sizeof(memory)));
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, !cnor_module_arena_pool_used(&pool));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module_pool", "invalid", run_case),
    lh_test_entry_initializer("module_pool", "independent", run_case),
    lh_test_entry_initializer("module_pool", "policy", run_case),
    lh_test_entry_initializer("module_pool", "identity", run_case),
    lh_test_entry_initializer("module_pool", "init_failure", run_case),
    lh_test_entry_initializer("module_pool", "stage_failure", run_case),
    lh_test_entry_initializer("module_pool", "release_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
