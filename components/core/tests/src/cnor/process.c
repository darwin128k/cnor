/**
 * @file
 * @brief Hosted user-session validation and address-space restoration tests.
 */
#include "cnor/process/preempt.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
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
    lh_test_require(test, cnor_virtual_init(&virtual_space, 4096, &backend));
    lh_test_require(test, cnor_space_init(&cpu, select));
    lh_test_require(test, cnor_syscall_init(&calls, entries, 1));
    lh_test_require(test, cnor_process_init(&session));
    lh_test_require(test, cnor_space_select(&cpu, &previous));
    if (!strcmp(selected, "exit"))
    {
        lh_test_require(test, cnor_process_run(&session, &cpu, &image, &calls, enter));
        lh_test_require(test, session.outcome == CNOR_PROCESS_EXITED && session.exit_code == 42 &&
                                  state.calls == 1);
        lh_test_require(test, active == &previous && cpu.active == &previous && !session.image &&
                                  !session.calls);
    }
    else if (!strcmp(selected, "fault"))
    {
        state.fault = true;
        lh_test_require(test, cnor_process_run(&session, &cpu, &image, &calls, enter));
        lh_test_require(
            test, session.outcome == CNOR_PROCESS_FAULTED && session.fault_address == 0x4000 &&
                      session.fault_reason == CNOR_EXCEPTION_PROTECTION && !state.calls);
        lh_test_require(test, active == &previous);
    }
    else if (!strcmp(selected, "yield") || !strcmp(selected, "block"))
    {
        lh_bool_t blocking = !strcmp(selected, "block");
        state.action = blocking ? CNOR_SYSCALL_BLOCK : CNOR_SYSCALL_YIELD;
        lh_test_require(test, cnor_process_run(&session, &cpu, &image, &calls, enter));
        lh_test_require(test, session.outcome ==
                                  (blocking ? CNOR_PROCESS_BLOCKED : CNOR_PROCESS_SUSPENDED));
        lh_test_require(test,
                        session.image == &image && session.calls == &calls && active == &previous);
        cnor_process_image_t other = image;
        lh_test_require(test, !cnor_process_run(&session, &cpu, &other, &calls, enter));
        lh_test_require(test, state.calls == 1 && active == &previous);
        state.action = CNOR_SYSCALL_EXIT;
        lh_test_require(test, cnor_process_run(&session, &cpu, &image, &calls, enter));
        lh_test_require(test, session.outcome == CNOR_PROCESS_EXITED && state.calls == 2 &&
                                  session.exit_code == 42 && !session.image && !session.calls &&
                                  active == &previous);
    }
    else if (!strcmp(selected, "task"))
    {
        cnor_process_task_t task;
        lh_test_require(test, !cnor_process_task_init(NULL, &cpu, &image, &calls, enter));
        lh_test_require(test, cnor_process_task_init(&task, &cpu, &image, &calls, enter));
        state.action = CNOR_SYSCALL_YIELD;
        lh_test_require(test, cnor_process_task_resume(&task) == CNOR_TASK_YIELDED);
        lh_test_require(test,
                        task.session.outcome == CNOR_PROCESS_SUSPENDED && active == &previous);
        state.action = CNOR_SYSCALL_BLOCK;
        lh_test_require(test, cnor_process_task_resume(&task) == CNOR_TASK_BLOCKED);
        lh_test_require(test, task.session.outcome == CNOR_PROCESS_BLOCKED && active == &previous);
        state.action = CNOR_SYSCALL_EXIT;
        lh_test_require(test, cnor_process_task_resume(&task) == CNOR_TASK_FINISHED);
        lh_test_require(test, task.session.outcome == CNOR_PROCESS_EXITED && state.calls == 3);
        lh_test_require(test, cnor_process_task_resume(&task) == CNOR_TASK_ERROR);
    }
    else if (!strcmp(selected, "preempt"))
    {
        cnor_process_preempt_t task;
        lh_test_require(test, !cnor_process_interrupt(NULL));
        lh_test_require(test, !cnor_process_interrupt(&session));
        lh_test_require(test,
                        !cnor_process_preempt_init(&task, &cpu, &image, &calls, enter_preempt, 0));
        lh_test_require(test,
                        cnor_process_preempt_init(&task, &cpu, &image, &calls, enter_preempt, 2));
        lh_test_require(test, !image.interrupt && task.image.interrupt);
        lh_test_require(test, cnor_process_preempt_resume(&task) == CNOR_TASK_YIELDED);
        lh_test_require(test, task.preemptions == 1 &&
                                  task.task.session.outcome == CNOR_PROCESS_SUSPENDED &&
                                  active == &previous);
        lh_test_require(test, !cnor_process_interrupt(&task.task.session));
        lh_test_require(test, cnor_process_preempt_resume(&task) == CNOR_TASK_FINISHED);
        lh_test_require(test, task.preemptions == 1 && task.task.session.exit_code == 42 &&
                                  active == &previous);
    }
    else if (!strcmp(selected, "invalid_mapping"))
    {
        state.entry_user = false;
        lh_test_require(test, !cnor_process_run(&session, &cpu, &image, &calls, enter));
        state.entry_user = true;
        state.entry_write = true;
        lh_test_require(test, !cnor_process_run(&session, &cpu, &image, &calls, enter));
        state.entry_write = false;
        state.stack_write = false;
        lh_test_require(test, !cnor_process_run(&session, &cpu, &image, &calls, enter));
        lh_test_require(test, active == &previous && !state.calls);
    }
    else if (!strcmp(selected, "entry_failure"))
    {
        state.refuse = true;
        lh_test_require(test, !cnor_process_run(&session, &cpu, &image, &calls, enter));
        lh_test_require(test, active == &previous && session.outcome == CNOR_PROCESS_IDLE &&
                                  !session.image);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, cnor_space_select(&cpu, NULL));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("process", "exit", run_case),
    lh_test_entry_initializer("process", "fault", run_case),
    lh_test_entry_initializer("process", "invalid_mapping", run_case),
    lh_test_entry_initializer("process", "entry_failure", run_case),
    lh_test_entry_initializer("process", "yield", run_case),
    lh_test_entry_initializer("process", "block", run_case),
    lh_test_entry_initializer("process", "task", run_case),
    lh_test_entry_initializer("process", "preempt", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
