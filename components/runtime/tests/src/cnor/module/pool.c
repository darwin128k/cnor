/**
 * @file
 * @brief Hosted independent arena reservations and rollback tests.
 */
#include "cnor/module/arena/pool.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Return test failure at the assertion site.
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
empty(const uint8_t *bytes, size_t size)
{
    for (size_t i = 0; i < size; ++i)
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
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for successful assertions.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    uint8_t memory[32], code_a[] = {1, 2, 3}, code_b[] = {4, 5, 6, 7};
    memset(memory, 0x55, sizeof(memory));
    peer_t peers[2] = {{0}, {0}};
    cnor_module_arena_backend_t backends[] = {
        {CNOR_MODULE_CODE_READ_ONLY, protect, sync, &peers[0]},
        {CNOR_MODULE_CODE_WX, protect, sync, &peers[1]}};
    cnor_module_arena_pool_slot_t slots[] = {{memory, 16, &backends[0], {0}, NULL},
                                             {memory + 16, 16, &backends[1], {0}, NULL}};
    cnor_module_arena_pool_t pool = {0};
    cnor_module_arena_pool_lease_t a = {0}, b = {0}, c = {0};
    if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_module_arena_pool_init(&pool, slots, 0));
        CHECK(!cnor_module_arena_pool_init(&pool, NULL, 2));
        CHECK(!cnor_module_arena_pool_init(&pool, slots, SIZE_MAX));
        slots[1].bytes = memory + 15;
        CHECK(!cnor_module_arena_pool_init(&pool, slots, 2));
        slots[1].bytes = memory + 16;
        slots[1].capacity = SIZE_MAX;
        CHECK(!cnor_module_arena_pool_init(&pool, slots, 2));
        slots[1].capacity = 16;
        slots[1].owner = &a;
        CHECK(!cnor_module_arena_pool_init(&pool, slots, 2));
        slots[1].owner = NULL;
        CHECK(!peers[0].transitions && !peers[1].transitions);
        CHECK(cnor_module_arena_pool_init(&pool, slots, 2));
        CHECK(!cnor_module_arena_pool_init(&pool, slots, 2));
        cnor_module_arena_pool_t copy = pool;
        CHECK(!cnor_module_arena_pool_acquire(&copy, &a, 1, CNOR_MODULE_CODE_FLAT));
        return 0;
    }
    CHECK(cnor_module_arena_pool_init(&pool, slots, 2));
    CHECK(!cnor_module_arena_pool_used(&pool));
    if (!strcmp(argv[1], "independent"))
    {
        CHECK(cnor_module_arena_pool_acquire(&pool, &a, 3, CNOR_MODULE_CODE_READ_ONLY));
        CHECK(empty(memory, 16) && memory[16] == 0x55);
        CHECK(!cnor_module_arena_pool_address(&a));
        CHECK(cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        CHECK(cnor_module_arena_pool_address(&a) == memory && peers[0].sealed);
        CHECK(cnor_module_arena_pool_acquire(&pool, &b, 4, CNOR_MODULE_CODE_WX));
        CHECK(cnor_module_arena_pool_stage(&b, code_b, sizeof(code_b)));
        CHECK(cnor_module_arena_pool_address(&b) == memory + 16 && peers[1].sealed);
        CHECK(cnor_module_arena_pool_used(&pool) == 2);
        CHECK(!cnor_module_arena_pool_acquire(&pool, &c, 1, CNOR_MODULE_CODE_FLAT));
        CHECK(cnor_module_arena_pool_release(&a) && empty(memory, 16));
        CHECK(peers[1].sealed && !memcmp(memory + 16, code_b, sizeof(code_b)));
        CHECK(cnor_module_arena_pool_used(&pool) == 1);
        CHECK(cnor_module_arena_pool_acquire(&pool, &c, 3, CNOR_MODULE_CODE_READ_ONLY));
        CHECK(cnor_module_arena_pool_stage(&c, code_a, sizeof(code_a)));
        CHECK(cnor_module_arena_pool_address(&c) == memory);
        CHECK(cnor_module_arena_pool_release(&c) && cnor_module_arena_pool_release(&b));
        CHECK(empty(memory, sizeof(memory)));
    }
    else if (!strcmp(argv[1], "policy"))
    {
        CHECK(!cnor_module_arena_pool_acquire(&pool, &a, 17, CNOR_MODULE_CODE_READ_ONLY));
        CHECK(!cnor_module_arena_pool_acquire(&pool, &a, 0, CNOR_MODULE_CODE_READ_ONLY));
        CHECK(!cnor_module_arena_pool_acquire(&pool, &a, 1, (cnor_module_code_policy_t)99));
        CHECK(!peers[0].transitions && !peers[1].transitions);
        CHECK(cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_WX));
        CHECK(a.index == 1 && !peers[0].transitions);
        CHECK(!cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_WX));
        CHECK(cnor_module_arena_pool_release(&a));
    }
    else if (!strcmp(argv[1], "identity"))
    {
        CHECK(cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        CHECK(!cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        cnor_module_arena_pool_lease_t copy = a;
        CHECK(!cnor_module_arena_pool_stage(&copy, code_a, sizeof(code_a)));
        CHECK(!cnor_module_arena_pool_release(&copy));
        CHECK(cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        CHECK(!cnor_module_arena_pool_address(&copy));
        CHECK(!cnor_module_arena_pool_stage(&a, code_b, sizeof(code_b)));
        CHECK(cnor_module_arena_pool_release(&a));
        CHECK(!cnor_module_arena_pool_release(&a));
        CHECK(cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_FLAT));
        CHECK(!cnor_module_arena_pool_release(&copy) && cnor_module_arena_pool_release(&b));
    }
    else if (!strcmp(argv[1], "init_failure"))
    {
        peers[0].fail_write = true;
        CHECK(!cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        CHECK(!a.pool && !cnor_module_arena_pool_used(&pool));
        CHECK(peers[0].transitions == 1 && !peers[1].transitions && memory[0] == 0x55);
        peers[0].fail_write = false;
        CHECK(cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        CHECK(cnor_module_arena_pool_release(&a));
    }
    else if (!strcmp(argv[1], "stage_failure"))
    {
        CHECK(cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_FLAT));
        peers[0].fail_seal = true;
        CHECK(!cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        CHECK(empty(memory, 16) && !cnor_module_arena_pool_address(&a));
        CHECK(cnor_module_arena_pool_used(&pool) == 1);
        CHECK(cnor_module_arena_pool_release(&a));
        CHECK(cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_FLAT));
        peers[0].fail_seal = false;
        CHECK(cnor_module_arena_pool_stage(&b, code_a, sizeof(code_a)));
        CHECK(cnor_module_arena_pool_release(&b));
    }
    else if (!strcmp(argv[1], "release_retry"))
    {
        CHECK(cnor_module_arena_pool_acquire(&pool, &a, 1, CNOR_MODULE_CODE_READ_ONLY));
        CHECK(cnor_module_arena_pool_stage(&a, code_a, sizeof(code_a)));
        CHECK(cnor_module_arena_pool_acquire(&pool, &b, 1, CNOR_MODULE_CODE_WX));
        CHECK(cnor_module_arena_pool_stage(&b, code_b, sizeof(code_b)));
        peers[0].fail_write = true;
        CHECK(!cnor_module_arena_pool_release(&a) && peers[0].sealed &&
              cnor_module_arena_pool_address(&a) == memory);
        CHECK(!memcmp(memory, code_a, sizeof(code_a)));
        CHECK(!cnor_module_arena_pool_acquire(&pool, &c, 1, CNOR_MODULE_CODE_FLAT));
        CHECK(cnor_module_arena_pool_used(&pool) == 2);
        peers[0].fail_write = false;
        CHECK(cnor_module_arena_pool_release(&a) && empty(memory, 16));
        CHECK(peers[1].sealed && !memcmp(memory + 16, code_b, sizeof(code_b)));
        CHECK(cnor_module_arena_pool_release(&b) && empty(memory, sizeof(memory)));
    }
    else
    {
        return 1;
    }
    CHECK(!cnor_module_arena_pool_used(&pool));
    return 0;
}
