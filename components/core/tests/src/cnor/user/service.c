/**
 * @file
 * @brief Hosted user descriptor access control, lifetime and isolation tests.
 */
#include "cnor/user/service.h"
#include "cnor/user/service/abi.h"
#include "cnor/service.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Invoke a test capability, counting actual calls.
 * @param[in,out] context Writable invocation counter.
 * @param[in] provider Leased test value.
 * @param[in] argument Scalar addend.
 * @return Returned test value.
 */
static cnor_syscall_result_t
invoke(void *context, const void *provider, lh_u32_t argument)
{
    lh_u32_t *count = context;
    const lh_u32_t *value = provider;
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
    lh_u32_t *calls = context;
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
call(cnor_user_service_t *table, lh_u32_t number, lh_u32_t first, lh_u32_t second)
{
    cnor_syscall_request_t req = {number, first, second};
    return cnor_user_service_call(table, &req);
}

/**
 * @brief Execute a selected user descriptor test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_service_registry_t registry;
    const cnor_service_t *services[1];
    lh_u32_t value = 42, calls = 0;
    cnor_service_capability_t capability = {"test", 1, &value};
    cnor_service_t service = {1, 0, NULL, 0, &capability, 1};
    const cnor_user_service_grant_t grants[] = {{7, 1, "test", 1, invoke, &calls, NULL},
                                                {8, 1, "test", 2, invoke, &calls, NULL},
                                                {9, 1, "test", 1, invoke, &calls, wait}};
    cnor_user_service_t first, second;
    cnor_user_service_slot_t slots[1], other[1];
    lh_test_require(test, cnor_service_init(&registry, services, 1));
    lh_test_require(test, cnor_service_publish(&registry, &service) == CNOR_SERVICE_OK);
    lh_test_require(test, cnor_user_service_init(&first, &registry, grants,
                                                 sizeof(grants) / sizeof(grants[0]), slots, 1));
    lh_test_require(test, cnor_user_service_init(&second, &registry, NULL, 0, other, 1));
    if (!strcmp(selected, "grant"))
    {
        lh_test_require(test,
                        call(&first, CNOR_USER_SERVICE_OPEN, 1, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_OPEN, 8, 0).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test,
                        call(&first, CNOR_USER_SERVICE_OPEN, 7, 1).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, !cnor_service_ref_count(&registry, 0) && !calls);
        cnor_syscall_result_t open = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0);
        lh_test_require(test, open.status == CNOR_SYSCALL_OK && open.value);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_INVOKE, open.value, 5).value == 47 &&
                                  calls == 1);
    }
    else if (!strcmp(selected, "stale"))
    {
        lh_u32_t old = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        lh_test_require(test, old && call(&first, CNOR_USER_SERVICE_CLOSE, old, 0).status ==
                                         CNOR_SYSCALL_OK);
        lh_u32_t fresh = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        lh_test_require(test, fresh && fresh != old);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_INVOKE, old, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_CLOSE, old, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        !calls && call(&first, CNOR_USER_SERVICE_INVOKE, fresh, 0).value == 42);
    }
    else if (!strcmp(selected, "isolation"))
    {
        lh_u32_t token = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        lh_test_require(test, token);
        lh_test_require(test, call(&second, CNOR_USER_SERVICE_INVOKE, token, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&second, CNOR_USER_SERVICE_CLOSE, token, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        call(&second, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        !calls && call(&first, CNOR_USER_SERVICE_INVOKE, token, 0).value == 42);
    }
    else if (!strcmp(selected, "capacity"))
    {
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_OK);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_BUSY);
    }
    else if (!strcmp(selected, "terminal"))
    {
        lh_u32_t token = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        lh_test_require(test, token && cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_BUSY);
        lh_test_require(test,
                        cnor_user_service_close_all(&first) && cnor_user_service_close_all(&first));
        lh_test_require(test, !cnor_service_ref_count(&registry, 0) &&
                                  cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
        lh_test_require(test,
                        call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_INVOKE, token, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        return;
    }
    else if (!strcmp(selected, "invalid"))
    {
        cnor_user_service_grant_t invalid[] = {grants[0], grants[0]};
        lh_test_require(test, !cnor_user_service_init(&first, &registry, invalid, 2, slots, 1));
        lh_test_require(test,
                        call(&first, CNOR_USER_SERVICE_INVOKE, 0, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&first, 0, 0, 0).status == CNOR_SYSCALL_UNSUPPORTED);
        lh_test_require(test, !calls && !cnor_service_ref_count(&registry, 0));
    }
    else if (!strcmp(selected, "wait"))
    {
        lh_u32_t token = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        lh_test_require(test, token);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_WAIT, token, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&second, CNOR_USER_SERVICE_WAIT, token, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, !calls);
        lh_test_require(test,
                        call(&first, CNOR_USER_SERVICE_CLOSE, token, 0).status == CNOR_SYSCALL_OK);
        lh_u32_t fresh = call(&first, CNOR_USER_SERVICE_OPEN, 9, 0).value;
        lh_test_require(test, fresh && fresh != token);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_WAIT, token, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_WAIT, fresh, 1).status ==
                                  CNOR_SYSCALL_DENIED);
        cnor_syscall_result_t result = call(&first, CNOR_USER_SERVICE_WAIT, fresh, 0);
        lh_test_require(test, result.action == CNOR_SYSCALL_BLOCK &&
                                  result.status == CNOR_SYSCALL_OK && calls == 1);
    }
    else if (!strcmp(selected, "exhaustion"))
    {
        first.next = UINT32_MAX;
        lh_u32_t last = call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).value;
        lh_test_require(test, last == UINT32_MAX);
        lh_test_require(test,
                        call(&first, CNOR_USER_SERVICE_CLOSE, last, 0).status == CNOR_SYSCALL_OK);
        lh_test_require(test, call(&first, CNOR_USER_SERVICE_OPEN, 7, 0).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test,
                    cnor_user_service_close_all(&first) && cnor_user_service_close_all(&second));
    lh_test_require(test, cnor_service_withdraw(&registry, 1) == CNOR_SERVICE_OK);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("user_service", "grant", run_case),
    lh_test_entry_initializer("user_service", "stale", run_case),
    lh_test_entry_initializer("user_service", "isolation", run_case),
    lh_test_entry_initializer("user_service", "capacity", run_case),
    lh_test_entry_initializer("user_service", "terminal", run_case),
    lh_test_entry_initializer("user_service", "invalid", run_case),
    lh_test_entry_initializer("user_service", "exhaustion", run_case),
    lh_test_entry_initializer("user_service", "wait", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
