/**
 * @file
 * @brief Hosted user-session validation and address-space restoration tests.
 */
#include "cnor/process/preempt.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Fail the current test if a condition is false.
 * @param[in] condition Assertion expression.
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
 * @brief Fake kernel-owned execution control.
 */
struct cnor_test_process
{
    /**
     * @brief Whether the entry mapping is user readable.
     */
    lh_bool_t entry_user;
    /**
     * @brief Whether the entry mapping permits user writes.
     */
    lh_bool_t entry_write;
    /**
     * @brief Whether stack mapping permits user writes.
     */
    lh_bool_t stack_write;
    /**
     * @brief Whether the native entry reports refusal.
     */
    lh_bool_t refuse;
    /**
     * @brief Whether native entry reports a memory fault instead of exiting.
     */
    lh_bool_t fault;
    /**
     * @brief Number of trusted exit handler calls.
     */
    unsigned calls;
    /**
     * @brief Disposition returned by the mock syscall handler.
     */
    cnor_syscall_action_t action;
};
/**
 * @brief Alias for fake kernel execution control.
 */
typedef struct cnor_test_process cnor_test_process_t;
/**
 * @brief Currently selected fake native address space.
 */
static void *active;

/**
 * @brief Unused fake page map operation.
 * @param[in,out] context Fake user mapping state.
 * @param[in] virtual_base Requested virtual base.
 * @param[in] physical_base Requested physical base.
 * @param[in] writable Requested write permission.
 * @param[in] user Requested user visibility.
 * @return false, because this fixture has fixed mappings.
 */
static lh_bool_t
map(void *context, lh_u64_t virtual_base, lh_u64_t physical_base, lh_bool_t writable,
    lh_bool_t user)
{
    (void)context;
    (void)virtual_base;
    (void)physical_base;
    (void)writable;
    (void)user;
    return false;
}

/**
 * @brief Unused fake unmap operation.
 * @param[in,out] context Fake mapping state.
 * @param[in] base Requested page base.
 * @return false because this fixture has fixed mappings.
 */
static lh_bool_t
unmap(void *context, lh_u64_t base)
{
    (void)context;
    (void)base;
    return false;
}

/**
 * @brief Report the test's code and stack permissions.
 * @param[in] context Fake user mapping state.
 * @param[in] base Requested virtual page.
 * @param[out] mapping Writable decoded entry.
 * @return true for the code or stack page.
 */
static lh_bool_t
lookup(void *context, lh_u64_t base, cnor_virtual_mapping_t *mapping)
{
    cnor_test_process_t *state = context;
    mapping->physical = base;
    if (base == 0x1000)
    {
        mapping->user = state->entry_user;
        mapping->writable = state->entry_write;
        return true;
    }
    if (base == 0x2000)
    {
        mapping->user = true;
        mapping->writable = state->stack_write;
        return true;
    }
    return false;
}

/**
 * @brief Mock native space selection.
 * @param[in,out] previous Active native context.
 * @param[in,out] next Requested native context.
 * @return true if current selection agrees with the caller.
 */
static lh_bool_t
select(void *previous, void *next)
{
    if (previous != active)
    {
        return false;
    }
    active = next;
    return true;
}

/**
 * @brief Trusted exit handler.
 * @param[in,out] context Trusted process state.
 * @param[in] request User exit code.
 * @return Terminal result.
 */
static cnor_syscall_result_t
exit_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_test_process_t *state = context;
    ++state->calls;
    cnor_syscall_result_t result = {state->action, CNOR_SYSCALL_OK, request->first};
    return result;
}

/**
 * @brief Mock native user-mode session, forwarding a terminal event.
 * @param[in,out] session Running session.
 * @param[in] entry User virtual entry.
 * @param[in] stack User virtual exclusive stack top.
 * @param[in] resume Whether the mock restores a suspended continuation.
 * @return true on simulated entry, false if refused.
 */
static lh_bool_t
enter(cnor_process_session_t *session, lh_uaddr_t entry, lh_uaddr_t stack, lh_bool_t resume)
{
    cnor_test_process_t *state = session->image->context;
    if (resume != (state->calls != 0))
    {
        return false;
    }
    if (active != session->image->native || entry != 0x1000 || stack != 0x3000 || state->refuse)
    {
        return false;
    }
    if (state->fault)
    {
        return cnor_process_fault(session, 0x4000, CNOR_EXCEPTION_PROTECTION);
    }
    cnor_syscall_request_t request = {1, 42, 0};
    cnor_syscall_result_t result;
    return !cnor_process_trap(session, &request, &result) && result.status == CNOR_SYSCALL_OK;
}

/**
 * @brief Mock one time-sliced user interval followed by explicit exit.
 * @param[in,out] session Running session.
 * @param[in] entry User virtual entry.
 * @param[in] stack User virtual exclusive stack top.
 * @param[in] resume Restore previously suspended continuation.
 * @return true if the expected timer policy or exit was observed.
 */
static lh_bool_t
enter_preempt(cnor_process_session_t *session, lh_uaddr_t entry, lh_uaddr_t stack, lh_bool_t resume)
{
    if (active != session->image->native || entry != 0x1000 || stack != 0x3000)
    {
        return false;
    }
    if (!resume)
    {
        return !cnor_process_interrupt(session) && cnor_process_interrupt(session) &&
               session->outcome == CNOR_PROCESS_SUSPENDED;
    }
    cnor_syscall_request_t request = {1, 42, 0};
    cnor_syscall_result_t result;
    return !cnor_process_interrupt(session) && !cnor_process_trap(session, &request, &result);
}

/**
 * @brief Execute the selected process contract test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_test_process_t state = {true, false, true, false, false, 0, CNOR_SYSCALL_EXIT};
    cnor_virtual_backend_t backend = {map, unmap, lookup, &state};
    cnor_virtual_t virtual_space;
    cnor_space_t cpu;
    cnor_syscall_t calls;
    cnor_process_session_t session;
    cnor_syscall_entry_t entries[] = {{1, exit_call}};
    int native, previous;
    cnor_process_image_t image = {&virtual_space, &native, 0x1000, 0x3000,
                                  &state,         &state,  NULL,   NULL};
    CHECK(argc == 2);
    CHECK(cnor_virtual_init(&virtual_space, 4096, &backend));
    CHECK(cnor_space_init(&cpu, select));
    CHECK(cnor_syscall_init(&calls, entries, 1));
    CHECK(cnor_process_init(&session));
    CHECK(cnor_space_select(&cpu, &previous));
    if (!strcmp(argv[1], "exit"))
    {
        CHECK(cnor_process_run(&session, &cpu, &image, &calls, enter));
        CHECK(session.outcome == CNOR_PROCESS_EXITED && session.exit_code == 42 &&
              state.calls == 1);
        CHECK(active == &previous && cpu.active == &previous && !session.image && !session.calls);
    }
    else if (!strcmp(argv[1], "fault"))
    {
        state.fault = true;
        CHECK(cnor_process_run(&session, &cpu, &image, &calls, enter));
        CHECK(session.outcome == CNOR_PROCESS_FAULTED && session.fault_address == 0x4000 &&
              session.fault_reason == CNOR_EXCEPTION_PROTECTION && !state.calls);
        CHECK(active == &previous);
    }
    else if (!strcmp(argv[1], "yield") || !strcmp(argv[1], "block"))
    {
        lh_bool_t blocking = !strcmp(argv[1], "block");
        state.action = blocking ? CNOR_SYSCALL_BLOCK : CNOR_SYSCALL_YIELD;
        CHECK(cnor_process_run(&session, &cpu, &image, &calls, enter));
        CHECK(session.outcome == (blocking ? CNOR_PROCESS_BLOCKED : CNOR_PROCESS_SUSPENDED));
        CHECK(session.image == &image && session.calls == &calls && active == &previous);
        cnor_process_image_t other = image;
        CHECK(!cnor_process_run(&session, &cpu, &other, &calls, enter));
        CHECK(state.calls == 1 && active == &previous);
        state.action = CNOR_SYSCALL_EXIT;
        CHECK(cnor_process_run(&session, &cpu, &image, &calls, enter));
        CHECK(session.outcome == CNOR_PROCESS_EXITED && state.calls == 2 &&
              session.exit_code == 42 && !session.image && !session.calls && active == &previous);
    }
    else if (!strcmp(argv[1], "task"))
    {
        cnor_process_task_t task;
        CHECK(!cnor_process_task_init(NULL, &cpu, &image, &calls, enter));
        CHECK(cnor_process_task_init(&task, &cpu, &image, &calls, enter));
        state.action = CNOR_SYSCALL_YIELD;
        CHECK(cnor_process_task_resume(&task) == CNOR_TASK_YIELDED);
        CHECK(task.session.outcome == CNOR_PROCESS_SUSPENDED && active == &previous);
        state.action = CNOR_SYSCALL_BLOCK;
        CHECK(cnor_process_task_resume(&task) == CNOR_TASK_BLOCKED);
        CHECK(task.session.outcome == CNOR_PROCESS_BLOCKED && active == &previous);
        state.action = CNOR_SYSCALL_EXIT;
        CHECK(cnor_process_task_resume(&task) == CNOR_TASK_FINISHED);
        CHECK(task.session.outcome == CNOR_PROCESS_EXITED && state.calls == 3);
        CHECK(cnor_process_task_resume(&task) == CNOR_TASK_ERROR);
    }
    else if (!strcmp(argv[1], "preempt"))
    {
        cnor_process_preempt_t task;
        CHECK(!cnor_process_interrupt(NULL));
        CHECK(!cnor_process_interrupt(&session));
        CHECK(!cnor_process_preempt_init(&task, &cpu, &image, &calls, enter_preempt, 0));
        CHECK(cnor_process_preempt_init(&task, &cpu, &image, &calls, enter_preempt, 2));
        CHECK(!image.interrupt && task.image.interrupt);
        CHECK(cnor_process_preempt_resume(&task) == CNOR_TASK_YIELDED);
        CHECK(task.preemptions == 1 && task.task.session.outcome == CNOR_PROCESS_SUSPENDED &&
              active == &previous);
        CHECK(!cnor_process_interrupt(&task.task.session));
        CHECK(cnor_process_preempt_resume(&task) == CNOR_TASK_FINISHED);
        CHECK(task.preemptions == 1 && task.task.session.exit_code == 42 && active == &previous);
    }
    else if (!strcmp(argv[1], "invalid_mapping"))
    {
        state.entry_user = false;
        CHECK(!cnor_process_run(&session, &cpu, &image, &calls, enter));
        state.entry_user = true;
        state.entry_write = true;
        CHECK(!cnor_process_run(&session, &cpu, &image, &calls, enter));
        state.entry_write = false;
        state.stack_write = false;
        CHECK(!cnor_process_run(&session, &cpu, &image, &calls, enter));
        CHECK(active == &previous && !state.calls);
    }
    else if (!strcmp(argv[1], "entry_failure"))
    {
        state.refuse = true;
        CHECK(!cnor_process_run(&session, &cpu, &image, &calls, enter));
        CHECK(active == &previous && session.outcome == CNOR_PROCESS_IDLE && !session.image);
    }
    else
    {
        return 2;
    }
    CHECK(cnor_space_select(&cpu, NULL));
    return 0;
}
