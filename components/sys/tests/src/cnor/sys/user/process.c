/**
 * @file
 * @brief Hosted tests of running programs by permission, waiting and cleanup.
 *
 * Processes, scheduler, launcher and system calls are the real ones. Only page
 * tables, physical memory and the user mode itself are simulated.
 */
#include "cnor/sys/user/process.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/sys/process/launch.h"
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "cnor/syscall.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Test page size in bytes.
 */
#ifndef CNOR_TEST_PAGE
#    define CNOR_TEST_PAGE 4096u
#endif /* CNOR_TEST_PAGE */
/**
 * @brief Read-only page of every process, also holding its pathname argument.
 */
#ifndef CNOR_TEST_CODE
#    define CNOR_TEST_CODE 0x1000u
#endif /* CNOR_TEST_CODE */
/**
 * @brief Writable stack page of every process.
 */
#ifndef CNOR_TEST_STACK
#    define CNOR_TEST_STACK 0x2000u
#endif /* CNOR_TEST_STACK */
/**
 * @brief Private pages of one process.
 */
#ifndef CNOR_TEST_PAGES
#    define CNOR_TEST_PAGES 2u
#endif /* CNOR_TEST_PAGES */
/**
 * @brief Number of jobs and process storage slots.
 */
#ifndef CNOR_TEST_SLOTS
#    define CNOR_TEST_SLOTS 3u
#endif /* CNOR_TEST_SLOTS */
/**
 * @brief Physical frames: every slot and the never executed test caller.
 */
#ifndef CNOR_TEST_FRAMES
#    define CNOR_TEST_FRAMES 8u
#endif /* CNOR_TEST_FRAMES */
/**
 * @brief First physical frame.
 */
#ifndef CNOR_TEST_BASE
#    define CNOR_TEST_BASE 0x10000u
#endif /* CNOR_TEST_BASE */
/**
 * @brief Exit code of the simple child program.
 */
#ifndef CNOR_TEST_CODE_CHILD
#    define CNOR_TEST_CODE_CHILD 0xfffffff7u
#endif /* CNOR_TEST_CODE_CHILD */
/**
 * @brief Exit code of a parent that saw exactly what it expected.
 */
#ifndef CNOR_TEST_CODE_PARENT
#    define CNOR_TEST_CODE_PARENT 0x51u
#endif /* CNOR_TEST_CODE_PARENT */
/**
 * @brief Exit code of a program with an unexpected result.
 */
#ifndef CNOR_TEST_CODE_WRONG
#    define CNOR_TEST_CODE_WRONG 0x52u
#endif /* CNOR_TEST_CODE_WRONG */
/**
 * @brief Test system call: end the program with a code.
 */
#ifndef CNOR_TEST_EXIT
#    define CNOR_TEST_EXIT 1u
#endif /* CNOR_TEST_EXIT */
/**
 * @brief Test system call: give up the current interval.
 */
#ifndef CNOR_TEST_YIELD
#    define CNOR_TEST_YIELD 2u
#endif /* CNOR_TEST_YIELD */

/**
 * @brief Behaviour of a simulated program.
 */
enum cnor_test_role
{
    /**
     * @brief Exit at once.
     */
    CNOR_TEST_ROLE_EXIT = 0,
    /**
     * @brief End with a memory fault.
     */
    CNOR_TEST_ROLE_FAULT,
    /**
     * @brief Yield forever.
     */
    CNOR_TEST_ROLE_SLEEP,
    /**
     * @brief Run a child, wait for it at once, then check and collect its result.
     */
    CNOR_TEST_ROLE_BLOCK,
    /**
     * @brief The same, but give the child time to end before waiting.
     */
    CNOR_TEST_ROLE_LATE,
    /**
     * @brief Run a child, let it start, request another one and exit.
     */
    CNOR_TEST_ROLE_LEAVE,
    /**
     * @brief Run a child and wait for it without looking at the result.
     */
    CNOR_TEST_ROLE_NEST,
    /**
     * @brief Try to serve the launcher from inside a running task.
     */
    CNOR_TEST_ROLE_SERVE
};
/**
 * @brief Alias for the behaviour of a simulated program.
 */
typedef enum cnor_test_role cnor_test_role_t;

/**
 * @brief Trusted policy of a program: what it does and what it may run.
 */
struct cnor_test_policy
{
    /**
     * @brief Behaviour.
     */
    cnor_test_role_t role;
    /**
     * @brief Programs it may run.
     */
    const cnor_sys_user_process_grant_t *grants;
    /**
     * @brief Number of programs it may run.
     */
    lh_usize_t count;
};
/**
 * @brief Alias for a trusted test policy.
 */
typedef struct cnor_test_policy cnor_test_policy_t;

/**
 * @brief Complete storage of one process.
 */
struct cnor_test_program
{
    /**
     * @brief Installed mappings, a zero address means unused.
     */
    cnor_process_page_t maps[CNOR_TEST_PAGES];
    /**
     * @brief Operations on the simulated page tables.
     */
    cnor_virtual_backend_t backend;
    /**
     * @brief Simulated virtual space.
     */
    cnor_virtual_t space;
    /**
     * @brief Page ownership records.
     */
    cnor_process_page_t records[CNOR_TEST_PAGES];
    /**
     * @brief Owned pages.
     */
    cnor_process_pages_t pages;
    /**
     * @brief Managed process.
     */
    cnor_process_instance_t instance;
    /**
     * @brief Checked user memory of this process.
     */
    cnor_user_memory_access_t access;
    /**
     * @brief Launch permissions of this process.
     */
    cnor_sys_user_process_t table;
    /**
     * @brief Readable user bytes at the code page.
     */
    char text[CNOR_TEST_PAGE];
    /**
     * @brief Behaviour.
     */
    cnor_test_role_t role;
    /**
     * @brief Position inside the program.
     */
    unsigned step;
    /**
     * @brief Token of the launched child.
     */
    lh_u32_t token;
    /**
     * @brief Number of successful native creations in this slot.
     */
    unsigned starts;
};
/**
 * @brief Alias for the storage of one process.
 */
typedef struct cnor_test_program cnor_test_program_t;

/**
 * @brief Process slots, followed by a caller that is never executed.
 */
static cnor_test_program_t programs[CNOR_TEST_SLOTS + 1u];
/**
 * @brief Simulated CPU root.
 */
static void *active;
/**
 * @brief Address-space selector.
 */
static cnor_space_t cpu;
/**
 * @brief Frame allocator shared by all processes.
 */
static cnor_physical_t physical;
/**
 * @brief Scheduler of all processes.
 */
static cnor_scheduler_t scheduler;
/**
 * @brief Launcher under test.
 */
static cnor_sys_process_launch_t launch;
/**
 * @brief System calls of all processes.
 */
static cnor_syscall_t calls;
/**
 * @brief Refuse the native creation.
 */
static lh_bool_t fail_start;
/**
 * @brief Refuse to remove mappings.
 */
static lh_bool_t fail_unmap;

/**
 * @brief Find a mapping record of one process.
 * @param[in,out] program Process storage.
 * @param[in] address Page base, zero to find an unused record.
 * @return Record or NULL.
 */
static cnor_process_page_t *
record_of(cnor_test_program_t *program, lh_u64_t address)
{
    for (lh_usize_t i = 0; i < CNOR_TEST_PAGES; ++i)
    {
        if (program->maps[i].address == address)
        {
            return &program->maps[i];
        }
    }
    return NULL;
}

/**
 * @brief Install a simulated mapping.
 * @param[in,out] context Process storage.
 * @param[in] address Virtual page base.
 * @param[in] frame Physical page base.
 * @param[in] writable Write permission, derived from the address here.
 * @param[in] user User visibility, always given here.
 * @return true if a record was unused.
 */
static lh_bool_t
map(void *context, lh_u64_t address, lh_u64_t frame, lh_bool_t writable, lh_bool_t user)
{
    cnor_process_page_t *record = record_of(context, 0);
    if (!record || !user || writable != (address == CNOR_TEST_STACK))
    {
        return false;
    }
    record->address = address;
    record->physical = frame;
    return true;
}

/**
 * @brief Remove a simulated mapping.
 * @param[in,out] context Process storage.
 * @param[in] address Virtual page base.
 * @return false while the test injects a failure.
 */
static lh_bool_t
unmap(void *context, lh_u64_t address)
{
    cnor_process_page_t *record = record_of(context, address);
    if (!record || fail_unmap)
    {
        return false;
    }
    record->address = 0;
    return true;
}

/**
 * @brief Look up a simulated mapping.
 * @param[in] context Process storage.
 * @param[in] address Virtual page base.
 * @param[out] mapping Found mapping.
 * @return true when mapped.
 */
static lh_bool_t
lookup(void *context, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    cnor_process_page_t *record = address ? record_of(context, address) : NULL;
    if (!record)
    {
        return false;
    }
    mapping->physical = record->physical;
    mapping->writable = address == CNOR_TEST_STACK;
    mapping->user = true;
    return true;
}

/**
 * @brief Accept the initialization of a frame without contents.
 * @param[in,out] context Unused.
 * @param[in] frame Unused frame base.
 * @param[in] page_bytes Unused page size.
 * @param[in] offset Unused offset.
 * @param[in] source Unused bytes.
 * @param[in] count Unused byte count.
 * @return true always.
 */
static lh_bool_t
fill(void *context, lh_u64_t frame, lh_usize_t page_bytes, lh_usize_t offset, const lh_u8_t *source,
     lh_usize_t count)
{
    (void)context;
    (void)frame;
    (void)page_bytes;
    (void)offset;
    (void)source;
    (void)count;
    return true;
}

/**
 * @brief Switch the simulated CPU root.
 * @param[in,out] previous Expected current root.
 * @param[in,out] next New root.
 * @return true on a consistent switch.
 */
static lh_bool_t
select_root(void *previous, void *next)
{
    if (previous != active)
    {
        return false;
    }
    active = next;
    return true;
}

/**
 * @brief Read the code page of a process.
 * @param[in,out] context Process storage.
 * @param[in] address Checked user address.
 * @param[out] data Kernel buffer.
 * @param[in] size Checked byte count.
 * @return true inside the code page.
 */
static lh_bool_t
read_user(void *context, lh_u32_t address, lh_u8_t *data, lh_usize_t size)
{
    cnor_test_program_t *program = context;
    if (address < CNOR_TEST_CODE || address - CNOR_TEST_CODE > sizeof(program->text) - size)
    {
        return false;
    }
    memcpy(data, program->text + address - CNOR_TEST_CODE, size);
    return true;
}

/**
 * @brief Write the stack page of a process, which shares its bytes with the code page here.
 * @param[in,out] context Process storage.
 * @param[in] address Checked user address.
 * @param[in] data Kernel bytes.
 * @param[in] size Checked byte count.
 * @return true inside the stack page.
 */
static lh_bool_t
write_user(void *context, lh_u32_t address, const lh_u8_t *data, lh_usize_t size)
{
    cnor_test_program_t *program = context;
    if (address < CNOR_TEST_STACK || address - CNOR_TEST_STACK > sizeof(program->text) - size)
    {
        return false;
    }
    memcpy(program->text + address - CNOR_TEST_STACK, data, size);
    return true;
}

/**
 * @brief Serve exit, yield and the launch system calls.
 * @param[in,out] context Process storage.
 * @param[in] request Scalar request.
 * @return Scalar result.
 */
static cnor_syscall_result_t
system_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_test_program_t *program = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_EXIT, CNOR_SYSCALL_OK, request->first};
    if (request->number == CNOR_TEST_EXIT)
    {
        return result;
    }
    if (request->number == CNOR_TEST_YIELD)
    {
        result.action = CNOR_SYSCALL_YIELD;
        return result;
    }
    return cnor_sys_user_process_call(&program->table, request);
}

/**
 * @brief Issue one system call of a running program.
 * @param[in,out] session Running session.
 * @param[in] number Operation.
 * @param[in] first Scalar argument.
 * @param[out] value Scalar result.
 * @return true if the program continues at once with a successful status.
 */
static bool
trap(cnor_process_session_t *session, lh_u32_t number, lh_u32_t first, lh_u32_t *value)
{
    cnor_syscall_request_t request = {number, first, 0};
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    bool resumed = cnor_process_trap(session, &request, &result);
    *value = result.value;
    return resumed && result.status == CNOR_SYSCALL_OK;
}

/**
 * @brief End a program.
 * @param[in,out] session Running session.
 * @param[in] code Exit code.
 * @return true as an accepted native return.
 */
static lh_bool_t
leave(cnor_process_session_t *session, lh_u32_t code)
{
    lh_u32_t ignored;
    return !trap(session, CNOR_TEST_EXIT, code, &ignored);
}

/**
 * @brief Execute a program until it leaves the simulated user mode.
 * @param[in,out] session Running session.
 * @param[in] entry Entry address.
 * @param[in] stack Exclusive stack top.
 * @param[in] resume Whether the program continues.
 * @return true on an accepted native return.
 */
static lh_bool_t
enter(cnor_process_session_t *session, lh_uaddr_t entry, lh_uaddr_t stack, lh_bool_t resume)
{
    cnor_test_program_t *program = session->image->context;
    lh_u32_t value;
    if (active != program || stack != CNOR_TEST_STACK + CNOR_TEST_PAGE ||
        resume != (program->step != 0))
    {
        return false;
    }
    unsigned step = program->step++;
    switch (program->role)
    {
    case CNOR_TEST_ROLE_EXIT:
        return leave(session, CNOR_TEST_CODE_CHILD);
    case CNOR_TEST_ROLE_FAULT:
        return cnor_process_fault(session, entry, CNOR_EXCEPTION_PROTECTION);
    case CNOR_TEST_ROLE_SLEEP:
        return !trap(session, CNOR_TEST_YIELD, 0, &value);
    case CNOR_TEST_ROLE_SERVE:
        return leave(session, cnor_sys_process_launch_serve(&launch) ? CNOR_TEST_CODE_WRONG
                                                                     : CNOR_TEST_CODE_PARENT);
    default:
        break;
    }
    if (!step)
    {
        if (!trap(session, CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, &program->token) ||
            !trap(session, CNOR_SYS_USER_PROCESS_STATUS, program->token, &value) ||
            value != CNOR_SYS_USER_PROCESS_LIVE)
        {
            return leave(session, CNOR_TEST_CODE_WRONG);
        }
        if (program->role == CNOR_TEST_ROLE_LATE || program->role == CNOR_TEST_ROLE_LEAVE)
        {
            return !trap(session, CNOR_TEST_YIELD, 0, &value);
        }
        /* The child has not even been created, so this wait has to suspend. */
        return !trap(session, CNOR_SYS_USER_PROCESS_WAIT, program->token, &value) &&
               session->outcome == CNOR_PROCESS_BLOCKED;
    }
    if (program->role == CNOR_TEST_ROLE_LEAVE)
    {
        return leave(session, trap(session, CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, &value)
                                  ? CNOR_TEST_CODE_PARENT
                                  : CNOR_TEST_CODE_WRONG);
    }
    if (program->role == CNOR_TEST_ROLE_LATE && step == 1u)
    {
        return !trap(session, CNOR_TEST_YIELD, 0, &value);
    }
    /* A second wait for an ended child returns at once in every role. */
    if (!trap(session, CNOR_SYS_USER_PROCESS_WAIT, program->token, &value) ||
        !trap(session, CNOR_SYS_USER_PROCESS_STATUS, program->token, &value) ||
        value != CNOR_SYS_USER_PROCESS_EXITED ||
        !trap(session, CNOR_SYS_USER_PROCESS_COLLECT, program->token, &value) ||
        value != CNOR_TEST_CODE_CHILD)
    {
        return leave(session, CNOR_TEST_CODE_WRONG);
    }
    return leave(session, CNOR_TEST_CODE_PARENT);
}

/**
 * @brief Give up the children of an ended process.
 * @param[in,out] context Process storage.
 * @param[in] image Inactive image.
 * @return true on success.
 */
static lh_bool_t
detach(void *context, const cnor_process_image_t *image)
{
    cnor_test_program_t *program = context;
    return active != image->native && cnor_sys_user_process_close_all(&program->table);
}

/**
 * @brief Prepare the memory and permissions of one process.
 * @param[in,out] program Storage without a live process.
 * @param[in] policy Trusted policy.
 * @param[in] argument Borrowed argument text.
 * @return true when both pages are mapped.
 */
static bool
prepare(cnor_test_program_t *program, const cnor_test_policy_t *policy, const char *argument)
{
    program->backend = (cnor_virtual_backend_t){map, unmap, lookup, program};
    program->access = (cnor_user_memory_access_t){&program->pages, read_user, write_user, program};
    program->role = policy->role;
    program->step = 0;
    strcpy(program->text, policy->count ? policy->grants[0].path : "");
    return cnor_virtual_init(&program->space, CNOR_TEST_PAGE, &program->backend) &&
           cnor_process_pages_init(&program->pages, &physical, &program->space, program->records,
                                   CNOR_TEST_PAGES, fill, NULL) &&
           cnor_process_pages_add(&program->pages, CNOR_TEST_CODE, false, 0, NULL, 0) &&
           cnor_process_pages_add(&program->pages, CNOR_TEST_STACK, true, 0, NULL, 0) &&
           cnor_sys_user_process_init(&program->table, &launch, policy->grants, policy->count,
                                      argument, &program->access);
}

/**
 * @brief Create the process of a job.
 * @param[in,out] context Unused, the storage is global.
 * @param[in] slot Process storage index.
 * @param[in] path Permitted path.
 * @param[in] argument Argument of the job.
 * @param[in] rights Trusted test policy.
 * @return Registered instance, or NULL while the test injects a failure.
 */
static cnor_process_instance_t *
start(void *context, lh_usize_t slot, const char *path, const char *argument, const void *rights)
{
    (void)context;
    cnor_test_program_t *program = &programs[slot];
    if (fail_start || active || slot >= CNOR_TEST_SLOTS || path[0] != '/' ||
        !prepare(program, rights, argument))
    {
        return NULL;
    }
    cnor_process_image_t image = {
        &program->space, program, CNOR_TEST_CODE, CNOR_TEST_STACK + CNOR_TEST_PAGE,
        program,         program, NULL,           NULL};
    cnor_process_instance_config_t config = {&cpu, &calls, enter, 0, NULL, program, detach};
    if (!cnor_process_instance_init(&program->instance, &program->pages, &image, &config) ||
        !cnor_process_instance_register(&program->instance, &scheduler))
    {
        return NULL;
    }
    ++program->starts;
    return &program->instance;
}

/**
 * @brief Issue a call of the never executed test caller.
 * @param[in] number Operation.
 * @param[in] first Scalar argument.
 * @param[in] second Scalar argument.
 * @return Scalar result.
 */
static cnor_syscall_result_t
call(lh_u32_t number, lh_u32_t first, lh_u32_t second)
{
    cnor_syscall_request_t request = {number, first, second};
    return cnor_sys_user_process_call(&programs[CNOR_TEST_SLOTS].table, &request);
}

/**
 * @brief Request a program for the test caller.
 * @param[in] path Pathname placed into its user memory.
 * @return Token, zero on refusal.
 */
static lh_u32_t
run(const char *path)
{
    strcpy(programs[CNOR_TEST_SLOTS].text, path);
    cnor_syscall_result_t result = call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, 0);
    return result.status == CNOR_SYSCALL_OK ? result.value : 0;
}

/**
 * @brief Query a state value for the test caller.
 * @param[in] token Live token.
 * @return ABI state value.
 */
static lh_u32_t
state(lh_u32_t token)
{
    return call(CNOR_SYS_USER_PROCESS_STATUS, token, 0).value;
}

/**
 * @brief Run the kernel loop until nothing is ready.
 * @return Last scheduler result.
 */
static cnor_scheduler_result_t
loop(void)
{
    cnor_scheduler_result_t result;
    do
    {
        (void)cnor_sys_process_launch_serve(&launch);
        result = cnor_scheduler_step(&scheduler);
    } while (result == CNOR_SCHEDULER_PROGRESS);
    return result;
}

/**
 * @brief Run one selected test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    memset(programs, 0, sizeof(programs));
    memset(&cpu, 0, sizeof(cpu));
    memset(&physical, 0, sizeof(physical));
    memset(&scheduler, 0, sizeof(scheduler));
    memset(&launch, 0, sizeof(launch));
    memset(&calls, 0, sizeof(calls));
    active = NULL;
    fail_start = fail_unmap = false;
    static const cnor_test_policy_t child = {CNOR_TEST_ROLE_EXIT, NULL, 0};
    static const cnor_test_policy_t faulty = {CNOR_TEST_ROLE_FAULT, NULL, 0};
    static const cnor_test_policy_t sleeper = {CNOR_TEST_ROLE_SLEEP, NULL, 0};
    static const cnor_test_policy_t server = {CNOR_TEST_ROLE_SERVE, NULL, 0};
    static const cnor_sys_user_process_grant_t to_child[] = {{"/bin/child", &child}};
    static const cnor_sys_user_process_grant_t to_sleeper[] = {{"/bin/sleep", &sleeper}};
    static const cnor_test_policy_t blocker = {CNOR_TEST_ROLE_BLOCK, to_child, 1};
    static const cnor_test_policy_t late = {CNOR_TEST_ROLE_LATE, to_child, 1};
    static const cnor_test_policy_t leaver = {CNOR_TEST_ROLE_LEAVE, to_sleeper, 1};
    static const cnor_test_policy_t inner = {CNOR_TEST_ROLE_NEST, to_sleeper, 1};
    static const cnor_sys_user_process_grant_t to_inner[] = {{"/bin/inner", &inner}};
    static const cnor_test_policy_t outer = {CNOR_TEST_ROLE_NEST, to_inner, 1};
    static const cnor_sys_user_process_grant_t grants[] = {
        {"/bin/child", &child},  {"/bin/fault", &faulty},  {"/bin/sleep", &sleeper},
        {"/bin/serve", &server}, {"/bin/block", &blocker}, {"/bin/late", &late},
        {"/bin/leave", &leaver}, {"/bin/outer", &outer}};
    const cnor_test_policy_t caller = {CNOR_TEST_ROLE_EXIT, grants,
                                       sizeof(grants) / sizeof(grants[0])};
    static const cnor_syscall_entry_t entries[] = {{CNOR_TEST_EXIT, system_call},
                                                   {CNOR_TEST_YIELD, system_call},
                                                   {CNOR_SYS_USER_PROCESS_RUN, system_call},
                                                   {CNOR_SYS_USER_PROCESS_WAIT, system_call},
                                                   {CNOR_SYS_USER_PROCESS_STATUS, system_call},
                                                   {CNOR_SYS_USER_PROCESS_COLLECT, system_call}};
    cnor_physical_page_t frames[CNOR_TEST_FRAMES];
    cnor_memory_range_t range = {CNOR_TEST_BASE, CNOR_TEST_FRAMES * CNOR_TEST_PAGE,
                                 CNOR_MEMORY_AVAILABLE};
    cnor_physical_config_t arena = {
        {CNOR_TEST_BASE, CNOR_TEST_FRAMES * CNOR_TEST_PAGE}, CNOR_TEST_PAGE, &range, 1, NULL, 0};
    cnor_task_slot_t tasks[CNOR_TEST_SLOTS];
    cnor_sys_process_launch_job_t jobs[CNOR_TEST_SLOTS];
    cnor_test_program_t *self = &programs[CNOR_TEST_SLOTS];
    lh_test_require(test, cnor_physical_init(&physical, frames, CNOR_TEST_FRAMES, &arena));
    lh_test_require(test,
                    cnor_space_init(&cpu, select_root) && cnor_syscall_init(&calls, entries, 6));
    lh_test_require(test, cnor_scheduler_init(&scheduler, tasks, CNOR_TEST_SLOTS));
    lh_test_require(test, !cnor_sys_process_launch_init(&launch, &scheduler, jobs, 0, start, NULL));
    lh_test_require(test, !cnor_sys_process_launch_init(&launch, &scheduler, jobs, CNOR_TEST_SLOTS,
                                                        NULL, NULL));
    lh_test_require(test, cnor_sys_process_launch_init(&launch, &scheduler, jobs, CNOR_TEST_SLOTS,
                                                       start, NULL));
    lh_test_require(test, prepare(self, &caller, NULL));

    if (!strcmp(selected, "run"))
    {
        lh_u32_t token = run("/bin/child");
        lh_test_require(test, token && state(token) == CNOR_SYS_USER_PROCESS_LIVE);
        lh_test_require(test, !scheduler.count && !programs[0].starts);
        lh_test_require(test, cnor_sys_process_launch_serve(&launch) && scheduler.count == 1);
        lh_test_require(test,
                        programs[0].starts == 1 && state(token) == CNOR_SYS_USER_PROCESS_LIVE);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_sys_process_launch_serve(&launch) && !scheduler.count);
        lh_test_require(test,
                        state(token) == CNOR_SYS_USER_PROCESS_EXITED && !programs[0].pages.count);
        cnor_syscall_result_t result = call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0);
        lh_test_require(test,
                        result.status == CNOR_SYSCALL_OK && result.value == CNOR_TEST_CODE_CHILD);
    }
    else if (!strcmp(selected, "argument"))
    {
        enum
        {
            offset = 64
        };

        strcpy(self->text, "/bin/sleep");
        strcpy(self->text + offset, "one two");
        cnor_syscall_result_t result =
            call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, CNOR_TEST_CODE + offset);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK);
        /* The child sees the text of the request, whatever the parent does afterwards. */
        strcpy(self->text + offset, "changed");
        lh_test_require(test, cnor_sys_process_launch_serve(&launch));
        cnor_syscall_request_t request = {CNOR_SYS_USER_PROCESS_ARGUMENT, CNOR_TEST_STACK, 8};
        result = cnor_sys_user_process_call(&programs[0].table, &request);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && result.value == 7);
        lh_test_require(test, !strcmp(programs[0].text, "one two"));
        request.second = 7;
        lh_test_require(test, cnor_sys_user_process_call(&programs[0].table, &request).status ==
                                  CNOR_SYSCALL_DENIED);
        request = (cnor_syscall_request_t){CNOR_SYS_USER_PROCESS_ARGUMENT, CNOR_TEST_CODE, 8};
        lh_test_require(test, cnor_sys_user_process_call(&programs[0].table, &request).status ==
                                  CNOR_SYSCALL_DENIED);
        /* A process without an argument has an empty one. */
        result = call(CNOR_SYS_USER_PROCESS_ARGUMENT, CNOR_TEST_STACK, 1);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && !result.value && !self->text[0]);
        /* Longest text that fits, then one byte more. */
        strcpy(self->text, "/bin/child");
        memset(self->text + offset, 'x', CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES);
        self->text[offset + CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES] = '\0';
        lh_test_require(
            test, call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, CNOR_TEST_CODE + offset).status ==
                      CNOR_SYSCALL_DENIED);
        lh_test_require(test, !cnor_sys_process_launch_request(&launch, self, "/bin/child",
                                                               self->text + offset, &child));
        lh_test_require(
            test,
            call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, CNOR_TEST_CODE + offset + 1).status ==
                CNOR_SYSCALL_OK);
    }
    else if (!strcmp(selected, "rights"))
    {
        cnor_sys_user_process_t table;
        const cnor_sys_user_process_grant_t twice[] = {{"/bin/a", NULL}, {"/bin/a", NULL}};
        const cnor_sys_user_process_grant_t relative[] = {{"bin/a", NULL}};
        const cnor_sys_user_process_grant_t dotted[] = {{"/bin/../a", NULL}};
        lh_test_require(
            test, !cnor_sys_user_process_init(&table, &launch, twice, 2, NULL, &self->access));
        lh_test_require(
            test, !cnor_sys_user_process_init(&table, &launch, relative, 1, NULL, &self->access));
        lh_test_require(
            test, !cnor_sys_user_process_init(&table, &launch, dotted, 1, NULL, &self->access));
        lh_test_require(test,
                        !cnor_sys_user_process_init(&table, &launch, NULL, 1, NULL, &self->access));
        lh_test_require(test,
                        !run("/bin/other") && !run("/bin/chil") && !run("/bin/child/") && !run(""));
        strcpy(self->text, "/bin/child");
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, 1).status ==
                                  CNOR_SYSCALL_DENIED);
        cnor_user_memory_access_t blind = {&self->pages, read_user, NULL, self};
        lh_test_require(test,
                        !cnor_sys_user_process_init(&table, &launch, grants, 1, NULL, &blind));
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_RUN, 0, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_RUN, UINT32_MAX, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_ARGUMENT + 1u, 0, 0).status ==
                                  CNOR_SYSCALL_UNSUPPORTED);
        memset(self->text, 'x', sizeof(self->text));
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        /* A path may end with the last byte before memory of somebody else. */
        lh_test_require(test, cnor_sys_user_process_close_all(&self->table) &&
                                  prepare(&programs[0], &caller, NULL));
        memcpy(programs[0].text + CNOR_TEST_PAGE - sizeof("/bin/child"), "/bin/child",
               sizeof("/bin/child"));
        cnor_syscall_request_t request = {
            CNOR_SYS_USER_PROCESS_RUN,
            CNOR_TEST_CODE + CNOR_TEST_PAGE - (lh_u32_t)sizeof("/bin/child"), 0};
        lh_test_require(test, cnor_sys_user_process_call(&programs[0].table, &request).status ==
                                  CNOR_SYSCALL_OK);
        lh_test_require(test, cnor_sys_user_process_close_all(&programs[0].table));
        lh_test_require(test, cnor_process_pages_release(&programs[0].pages));
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, 0).status ==
                                  CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "token"))
    {
        cnor_sys_user_process_t other;
        lh_test_require(test,
                        cnor_sys_user_process_init(&other, &launch, NULL, 0, NULL, &self->access));
        lh_u32_t token = run("/bin/child");
        lh_test_require(test, token && loop() == CNOR_SCHEDULER_IDLE);
        for (lh_u32_t number = CNOR_SYS_USER_PROCESS_WAIT; number <= CNOR_SYS_USER_PROCESS_COLLECT;
             ++number)
        {
            cnor_syscall_request_t request = {number, token, 0};
            lh_test_require(test, cnor_sys_user_process_call(&other, &request).status ==
                                      CNOR_SYSCALL_DENIED);
            lh_test_require(test, call(number, 0, 0).status == CNOR_SYSCALL_DENIED);
            lh_test_require(test, call(number, token, 1).status == CNOR_SYSCALL_DENIED);
        }
        lh_test_require(test,
                        call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0).status == CNOR_SYSCALL_OK);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, run("/bin/child") > token);
        lh_test_require(test,
                        call(CNOR_SYS_USER_PROCESS_STATUS, token, 0).status == CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "wait") || !strcmp(selected, "blocked") || !strcmp(selected, "busy"))
    {
        lh_u32_t token = run(!strcmp(selected, "wait")      ? "/bin/late"
                             : !strcmp(selected, "blocked") ? "/bin/block"
                                                            : "/bin/serve");
        lh_test_require(test, token && loop() == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, state(token) == CNOR_SYS_USER_PROCESS_EXITED);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0).value ==
                                  CNOR_TEST_CODE_PARENT);
        lh_test_require(test, programs[1].starts == (strcmp(selected, "busy") ? 1u : 0u));
    }
    else if (!strcmp(selected, "fault"))
    {
        lh_u32_t token = run("/bin/fault");
        lh_test_require(test, token && loop() == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, state(token) == CNOR_SYS_USER_PROCESS_FAULTED);
        cnor_syscall_result_t result = call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && !result.value);
    }
    else if (!strcmp(selected, "failed"))
    {
        /* The same slot must work again after a failed creation. */
        fail_start = true;
        lh_u32_t token = run("/bin/child");
        lh_test_require(test, token && cnor_sys_process_launch_serve(&launch) && !scheduler.count);
        lh_test_require(test, state(token) == CNOR_SYS_USER_PROCESS_FAILED);
        lh_test_require(test,
                        call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0).status == CNOR_SYSCALL_OK);
        fail_start = false;
        token = run("/bin/child");
        lh_test_require(test, token && loop() == CNOR_SCHEDULER_IDLE && programs[0].starts == 1);
        lh_test_require(test, state(token) == CNOR_SYS_USER_PROCESS_EXITED);
    }
    else if (!strcmp(selected, "cancelled"))
    {
        lh_u32_t token = run("/bin/sleep");
        lh_test_require(test, token && cnor_sys_process_launch_serve(&launch));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_process_instance_cancel(&programs[0].instance));
        lh_test_require(test, cnor_sys_process_launch_serve(&launch));
        lh_test_require(test, state(token) == CNOR_SYS_USER_PROCESS_CANCELLED);
    }
    else if (!strcmp(selected, "full"))
    {
        lh_u32_t first = run("/bin/sleep");
        lh_test_require(test, first && run("/bin/child") && run("/bin/child"));
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, 0).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_COLLECT, first, 0).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, cnor_sys_process_launch_serve(&launch));
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_COLLECT, first, 0).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_sys_process_launch_serve(&launch) && !run("/bin/child"));
        lh_test_require(test, state(first + 1u) == CNOR_SYS_USER_PROCESS_EXITED);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_COLLECT, first + 1u, 0).status ==
                                  CNOR_SYSCALL_OK);
        lh_test_require(test, run("/bin/child") == first + 3u);
    }
    else if (!strcmp(selected, "orphan"))
    {
        lh_u32_t token = run("/bin/leave");
        lh_test_require(test, token && loop() == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, state(token) == CNOR_SYS_USER_PROCESS_EXITED);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0).value ==
                                  CNOR_TEST_CODE_PARENT);
        /* The sleeping child is cancelled, the second request was never carried out. */
        lh_test_require(test, programs[1].starts == 1 && !programs[2].starts && !scheduler.count);
        lh_test_require(test, cnor_process_instance_session(&programs[1].instance)->outcome ==
                                  CNOR_PROCESS_CANCELLED);
        lh_test_require(test, jobs[1].status == CNOR_SYS_PROCESS_LAUNCH_FREE &&
                                  jobs[2].status == CNOR_SYS_PROCESS_LAUNCH_FREE);
    }
    else if (!strcmp(selected, "nested"))
    {
        lh_u32_t token = run("/bin/outer");
        lh_test_require(test, token);
        for (lh_usize_t i = 0; i < CNOR_TEST_SLOTS * 2u; ++i)
        {
            lh_test_require(test, cnor_sys_process_launch_serve(&launch));
            lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        }
        lh_test_require(test, scheduler.count == CNOR_TEST_SLOTS);
        lh_test_require(test, cnor_process_instance_session(&programs[0].instance)->outcome ==
                                  CNOR_PROCESS_BLOCKED);
        lh_test_require(test, cnor_process_instance_session(&programs[1].instance)->outcome ==
                                  CNOR_PROCESS_BLOCKED);
        /* One call takes down the whole chain below a process that was given up. */
        lh_test_require(test, cnor_sys_user_process_close_all(&self->table));
        lh_test_require(test, cnor_sys_process_launch_serve(&launch) && !scheduler.count);
        for (lh_usize_t i = 0; i < CNOR_TEST_SLOTS; ++i)
        {
            lh_test_require(test, jobs[i].status == CNOR_SYS_PROCESS_LAUNCH_FREE &&
                                      !programs[i].pages.count);
        }
    }
    else if (!strcmp(selected, "reap_retry") || !strcmp(selected, "orphan_retry"))
    {
        bool given_up = !strcmp(selected, "orphan_retry");
        lh_u32_t token = run(given_up ? "/bin/sleep" : "/bin/child");
        lh_test_require(test, token && cnor_sys_process_launch_serve(&launch));
        fail_unmap = true;
        lh_test_require(test, cnor_scheduler_step(&scheduler) ==
                                  (given_up ? CNOR_SCHEDULER_PROGRESS : CNOR_SCHEDULER_FAILURE));
        if (given_up)
        {
            lh_test_require(test, cnor_sys_user_process_close_all(&self->table));
        }
        lh_test_require(test, !cnor_sys_process_launch_serve(&launch) &&
                                  !cnor_sys_process_launch_serve(&launch));
        lh_test_require(test,
                        jobs[0].status == CNOR_SYS_PROCESS_LAUNCH_LIVE && programs[0].pages.count);
        fail_unmap = false;
        lh_test_require(test, cnor_sys_process_launch_serve(&launch) && !programs[0].pages.count);
        lh_test_require(test, jobs[0].status == (given_up ? CNOR_SYS_PROCESS_LAUNCH_FREE
                                                          : CNOR_SYS_PROCESS_LAUNCH_EXITED));
        lh_test_require(test, jobs[0].code == (given_up ? 0 : CNOR_TEST_CODE_CHILD));
    }
    else if (!strcmp(selected, "exhaustion"))
    {
        launch.next = UINT32_MAX;
        lh_test_require(test, run("/bin/child") == UINT32_MAX && !run("/bin/child"));
        lh_test_require(test, loop() == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_COLLECT, UINT32_MAX, 0).value ==
                                  CNOR_TEST_CODE_CHILD);
        lh_test_require(test, call(CNOR_SYS_USER_PROCESS_RUN, CNOR_TEST_CODE, 0).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }

    /* Whatever happened, giving up the caller must return every frame. */
    lh_test_require(test, cnor_sys_user_process_close_all(&self->table));
    lh_test_require(test, cnor_sys_process_launch_serve(&launch) && !scheduler.count && !active);
    lh_test_require(test, cnor_process_pages_release(&self->pages));
    for (lh_usize_t i = 0; i < CNOR_TEST_FRAMES; ++i)
    {
        lh_u64_t frame;
        lh_test_require(test, cnor_physical_allocate(&physical, &frame));
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("sys.user_process", "run", run_case),
    lh_test_entry_initializer("sys.user_process", "argument", run_case),
    lh_test_entry_initializer("sys.user_process", "rights", run_case),
    lh_test_entry_initializer("sys.user_process", "token", run_case),
    lh_test_entry_initializer("sys.user_process", "wait", run_case),
    lh_test_entry_initializer("sys.user_process", "blocked", run_case),
    lh_test_entry_initializer("sys.user_process", "busy", run_case),
    lh_test_entry_initializer("sys.user_process", "fault", run_case),
    lh_test_entry_initializer("sys.user_process", "failed", run_case),
    lh_test_entry_initializer("sys.user_process", "cancelled", run_case),
    lh_test_entry_initializer("sys.user_process", "full", run_case),
    lh_test_entry_initializer("sys.user_process", "orphan", run_case),
    lh_test_entry_initializer("sys.user_process", "nested", run_case),
    lh_test_entry_initializer("sys.user_process", "reap_retry", run_case),
    lh_test_entry_initializer("sys.user_process", "orphan_retry", run_case),
    lh_test_entry_initializer("sys.user_process", "exhaustion", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
