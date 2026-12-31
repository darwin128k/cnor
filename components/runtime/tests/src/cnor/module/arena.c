/**
 * @file
 * @brief Hosted code-arena policy and rollback tests.
 */
#include "cnor/module/arena.h"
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
 * @brief Run selected protection lifecycle test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for successful assertions.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    uint8_t memory[16], code[4] = {1, 2, 3, 4};
    memset(memory, 0x55, sizeof(memory));
    peer_t peer = {0};
    cnor_module_arena_t arena = {0};
    cnor_module_arena_backend_t backend = {CNOR_MODULE_CODE_READ_ONLY, protect, sync, &peer};
    if (!strcmp(argv[1], "strength"))
    {
        CHECK(
            !cnor_module_arena_init(&arena, memory, sizeof(memory), &backend, CNOR_MODULE_CODE_WX));
        CHECK(!peer.transitions && memory[0] == 0x55);
        backend.policy = CNOR_MODULE_CODE_FLAT;
        CHECK(!cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                      CNOR_MODULE_CODE_READ_ONLY));
        CHECK(!peer.transitions);
        CHECK(cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                     CNOR_MODULE_CODE_FLAT));
        CHECK(cnor_module_arena_stage(&arena, code, sizeof(code)));
        CHECK(cnor_module_arena_release(&arena) && empty(memory, sizeof(memory)));
        return 0;
    }
    if (!strcmp(argv[1], "init_failure"))
    {
        peer.fail_write = true;
        CHECK(!cnor_module_arena_init(&arena, memory, sizeof(memory), &backend,
                                      CNOR_MODULE_CODE_READ_ONLY));
        CHECK(!peer.syncs && memory[0] == 0x55);
        return 0;
    }
    backend.policy = CNOR_MODULE_CODE_WX;
    CHECK(cnor_module_arena_init(&arena, memory, sizeof(memory), &backend, CNOR_MODULE_CODE_WX));
    CHECK(empty(memory, sizeof(memory)) && !arena.sealed && !peer.sealed && peer.syncs == 1);
    if (!strcmp(argv[1], "bounds"))
    {
        CHECK(!cnor_module_arena_stage(&arena, memory, 4));
        CHECK(!cnor_module_arena_stage(&arena, memory + 12, 4));
        CHECK(!cnor_module_arena_stage(&arena, NULL, 4));
        CHECK(!cnor_module_arena_stage(&arena, code, 0));
        CHECK(!cnor_module_arena_stage(&arena, code, sizeof(memory) + 1));
        CHECK(peer.transitions == 1 && peer.syncs == 1 && empty(memory, sizeof(memory)));
        return 0;
    }
    if (!strcmp(argv[1], "seal_failure"))
    {
        peer.fail_seal = true;
        CHECK(!cnor_module_arena_stage(&arena, code, sizeof(code)));
        CHECK(!arena.sealed && !peer.sealed && empty(memory, sizeof(memory)) && peer.syncs == 3);
        peer.fail_seal = false;
    }
    CHECK(cnor_module_arena_stage(&arena, code, sizeof(code)));
    CHECK(arena.sealed && peer.sealed && !memcmp(memory, code, sizeof(code)) &&
          empty(memory + sizeof(code), sizeof(memory) - sizeof(code)));
    CHECK(!cnor_module_arena_stage(&arena, code, sizeof(code)));
    CHECK(!cnor_module_arena_init(&arena, memory, sizeof(memory), &backend, CNOR_MODULE_CODE_WX));
    CHECK(arena.sealed && peer.sealed && !memcmp(memory, code, sizeof(code)));
    if (!strcmp(argv[1], "release_retry"))
    {
        peer.fail_write = true;
        CHECK(!cnor_module_arena_release(&arena));
        CHECK(arena.sealed && peer.sealed && !memcmp(memory, code, sizeof(code)));
        peer.fail_write = false;
    }
    CHECK(cnor_module_arena_release(&arena));
    CHECK(!arena.sealed && !peer.sealed && empty(memory, sizeof(memory)));
    CHECK(!cnor_module_arena_release(&arena));
    return 0;
}
