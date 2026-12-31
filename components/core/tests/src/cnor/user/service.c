/**
 * @file
 * @brief Hosted user descriptor access control, lifetime and isolation tests.
 */
#include "cnor/user/service.h"
#include "cnor/user/service/abi.h"
#include "cnor/service.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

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
 * @brief Invoke a test capability, counting actual calls.
 * @param[in,out] context Writable invocation counter.
 * @param[in] provider Leased test value.
 * @param[in] argument Scalar addend.
 * @return Returned test value.
 */
static cnor_syscall_result_t
invoke(void *context, const void *provider, uint32_t argument)
{
    uint32_t *count = context;
    const uint32_t *value = provider;
    ++*count;
    return (cnor_syscall_result_t){CNOR_SYSCALL_RETURN, CNOR_SYSCALL_OK, *value + argument};
}

/**
 * @brief A trusted test wait callback reporting an already registered wait.
 * @param[in,out] context Invocation count.
 * @param[in] provider Leased test value.
 * @return Blocking disposition.
 */
static cnor_syscall_result_t
wait(void *context, const void *provider)
{
    (void)provider;
    uint32_t *calls = context;
    ++*calls;
    return (cnor_syscall_result_t){CNOR_SYSCALL_BLOCK, CNOR_SYSCALL_OK, 0};
}

/**
 * @brief Invoke the register-only ABI with a trusted table.
 * @param[in,out] table Initialized descriptor namespace.
 * @param[in] number Operation.
 * @param[in] first Scalar argument.
 * @param[in] second Scalar argument.
 * @return Common syscall result.
 */
static cnor_syscall_result_t
call(cnor_user_service_t *table, uint32_t number, uint32_t first, uint32_t second)
{
    cnor_syscall_request_t req = {number, first, second};
    return cnor_user_service_call(table, &req);
}

/**
 * @brief Execute a selected user descriptor test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one on failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    cnor_service_registry_t registry;
    const cnor_service_t *services[1];
    uint32_t value = 42, calls = 0;
    cnor_service_capability_t capability = {"test", 1, &value};
    cnor_service_t service = {1, 0, NULL, 0, &capability, 1};
    const cnor_user_service_grant_t grants[] = {{7, 1, "test", 1, invoke, &calls, NULL},
                                                {8, 1, "test", 2, invoke, &calls, NULL},
                                                {9, 1, "test", 1, invoke, &calls, wait}};
    cnor_user_service_t first, second;
    cnor_user_service_slot_t slots[1], other[1];
    CHECK(cnor_service_init(&registry, services, 1));
    CHECK(cnor_service_publish(&registry, &service) == CNOR_SERVICE_OK);
    CHECK(cnor_user_service_init(&first, &registry, grants, sizeof(grants) / sizeof(grants[0]),
                                 slots, 1));
    CHECK(cnor_user_service_init(&second, &registry, NULL, 0, other, 1));
    if (!strcmp(argv[1], "grant"))
    {
        CHECK(call(&first, CNOR_USER_SERVICE_OPEN, 1, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&first, CNOR_USER_SERVICE_OPEN, 8, 0).status == CNOR_SYSCALL_UNAVAILABLE);
        CHECK(call(&first, CNOR_USER_SERVICE_OPEN, 7, 1).status == CNOR_SYSCALL_DENIED);
        CHECK(!registry.leases && !calls);
        cnor_syscall_result_t open = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0);
        CHECK(open.status == CNOR_SYSCALL_OK && open.value);
        CHECK(call(&first, CNOR_USER_SERVICE_INVOKE, open.value, 5).value == 47 && calls == 1);
    }
    else if (!strcmp(argv[1], "stale"))
    {
        uint32_t old = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        CHECK(old && call(&first, CNOR_USER_SERVICE_CLOSE, old, 0).status == CNOR_SYSCALL_OK);
        uint32_t fresh = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        CHECK(fresh && fresh != old);
        CHECK(call(&first, CNOR_USER_SERVICE_INVOKE, old, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&first, CNOR_USER_SERVICE_CLOSE, old, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(!calls && call(&first, CNOR_USER_SERVICE_INVOKE, fresh, 0).value == 42);
    }
    else if (!strcmp(argv[1], "isolation"))
    {
        uint32_t token = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        CHECK(token);
        CHECK(call(&second, CNOR_USER_SERVICE_INVOKE, token, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&second, CNOR_USER_SERVICE_CLOSE, token, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&second, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(!calls && call(&first, CNOR_USER_SERVICE_INVOKE, token, 0).value == 42);
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        CHECK(call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_OK);
        CHECK(call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_UNAVAILABLE);
        CHECK(cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_BUSY);
    }
    else if (!strcmp(argv[1], "terminal"))
    {
        uint32_t token = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        CHECK(token && cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_BUSY);
        CHECK(cnor_user_service_close_all(&first) && cnor_user_service_close_all(&first));
        CHECK(!registry.leases && cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
        CHECK(call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&first, CNOR_USER_SERVICE_INVOKE, token, 0).status == CNOR_SYSCALL_DENIED);
        return 0;
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        cnor_user_service_grant_t invalid[] = {grants[0], grants[0]};
        CHECK(!cnor_user_service_init(&first, &registry, invalid, 2, slots, 1));
        CHECK(call(&first, CNOR_USER_SERVICE_INVOKE, 0, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&first, 0, 0, 0).status == CNOR_SYSCALL_UNSUPPORTED);
        CHECK(!calls && !registry.leases);
    }
    else if (!strcmp(argv[1], "wait"))
    {
        uint32_t token = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        CHECK(token);
        CHECK(call(&first, CNOR_USER_SERVICE_WAIT, token, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&second, CNOR_USER_SERVICE_WAIT, token, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(!calls);
        CHECK(call(&first, CNOR_USER_SERVICE_CLOSE, token, 0).status == CNOR_SYSCALL_OK);
        uint32_t fresh = call(&first, CNOR_USER_SERVICE_OPEN, 9, 0).value;
        CHECK(fresh && fresh != token);
        CHECK(call(&first, CNOR_USER_SERVICE_WAIT, token, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&first, CNOR_USER_SERVICE_WAIT, fresh, 1).status == CNOR_SYSCALL_DENIED);
        cnor_syscall_result_t result = call(&first, CNOR_USER_SERVICE_WAIT, fresh, 0);
        CHECK(result.action == CNOR_SYSCALL_BLOCK && result.status == CNOR_SYSCALL_OK &&
              calls == 1);
    }
    else if (!strcmp(argv[1], "exhaustion"))
    {
        first.next = UINT32_MAX;
        uint32_t last = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        CHECK(last == UINT32_MAX);
        CHECK(call(&first, CNOR_USER_SERVICE_CLOSE, last, 0).status == CNOR_SYSCALL_OK);
        CHECK(call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_UNAVAILABLE);
    }
    else
    {
        return 2;
    }
    CHECK(cnor_user_service_close_all(&first) && cnor_user_service_close_all(&second));
    CHECK(cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
    return 0;
}
