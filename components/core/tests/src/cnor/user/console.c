/**
 * @file
 * @brief Hosted tests of reading, printing and waiting on the console from a process.
 */
#include "cnor/user/console.h"
#include "cnor/user/console/abi.h"
#include "cnor/console/input.h"
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Size of one simulated page in bytes.
 */
#ifndef CNOR_TEST_PAGE
#    define CNOR_TEST_PAGE 4096u
#endif /* CNOR_TEST_PAGE */
/**
 * @brief First writable page of the process; a second one follows.
 */
#ifndef CNOR_TEST_DATA
#    define CNOR_TEST_DATA 0x1000u
#endif /* CNOR_TEST_DATA */
/**
 * @brief Read-only page of the process.
 */
#ifndef CNOR_TEST_RO
#    define CNOR_TEST_RO 0x3000u
#endif /* CNOR_TEST_RO */
/**
 * @brief Mapped user page that belongs to another process.
 */
#ifndef CNOR_TEST_FOREIGN
#    define CNOR_TEST_FOREIGN 0x4000u
#endif /* CNOR_TEST_FOREIGN */

/**
 * @brief Output seen by the simulated terminal.
 */
struct cnor_test_output
{
    /**
     * @brief Printed bytes.
     */
    char data[256];
    /**
     * @brief Number of printed bytes.
     */
    lh_usize_t size;
    /**
     * @brief Whether the terminal refuses everything.
     */
    lh_bool_t broken;
};
/**
 * @brief Alias for the simulated terminal output.
 */
typedef struct cnor_test_output cnor_test_output_t;

/**
 * @brief A process that waits for input and then takes it.
 */
struct cnor_test_task
{
    /**
     * @brief Console permissions of the process.
     */
    cnor_user_console_t *console;
    /**
     * @brief Number of intervals that it ran.
     */
    unsigned intervals;
    /**
     * @brief Number of bytes that it received.
     */
    lh_u32_t received;
};
/**
 * @brief Alias for the waiting process.
 */
typedef struct cnor_test_task cnor_test_task_t;

/**
 * @brief Simulated memory of the process.
 */
static lh_u8_t bytes[CNOR_TEST_PAGE * 3u];

/**
 * @brief Look up immutable test translations, including the foreign page.
 * @param[in] context Unused.
 * @param[in] address Requested page base.
 * @param[out] mapping Resolved mapping.
 * @return true for the configured range.
 */
static lh_bool_t
lookup(void *context, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    (void)context;
    if (address < CNOR_TEST_DATA || address > CNOR_TEST_FOREIGN || address % CNOR_TEST_PAGE)
    {
        return false;
    }
    mapping->physical = address + 0x8000u;
    mapping->user = true;
    mapping->writable = address != CNOR_TEST_RO;
    return true;
}

/**
 * @brief Reject unused map operations.
 * @param[in,out] context Unused.
 * @param[in] address Virtual base.
 * @param[in] physical Physical base.
 * @param[in] writable Write permission.
 * @param[in] user User visibility.
 * @return false, no mapping made.
 */
static lh_bool_t
map(void *context, lh_u64_t address, lh_u64_t physical, lh_bool_t writable, lh_bool_t user)
{
    (void)context;
    (void)address;
    (void)physical;
    (void)writable;
    (void)user;
    return false;
}

/**
 * @brief Reject unused unmap operations.
 * @param[in,out] context Unused.
 * @param[in] address Virtual base.
 * @return false.
 */
static lh_bool_t
unmap(void *context, lh_u64_t address)
{
    (void)context;
    (void)address;
    return false;
}

/**
 * @brief Copy checked bytes out of the simulated memory.
 * @param[in,out] context Unused.
 * @param[in] address Checked user address.
 * @param[out] data Kernel destination.
 * @param[in] size Checked byte count.
 * @return true inside the memory.
 */
static lh_bool_t
read_user(void *context, lh_u32_t address, lh_u8_t *data, lh_usize_t size)
{
    (void)context;
    if (address < CNOR_TEST_DATA || size > sizeof(bytes) - (address - CNOR_TEST_DATA))
    {
        return false;
    }
    memcpy(data, bytes + address - CNOR_TEST_DATA, size);
    return true;
}

/**
 * @brief Copy kernel bytes into the simulated writable memory.
 * @param[in,out] context Unused.
 * @param[in] address Checked user address.
 * @param[in] data Kernel source.
 * @param[in] size Checked byte count.
 * @return true inside the writable pages.
 */
static lh_bool_t
write_user(void *context, lh_u32_t address, const lh_u8_t *data, lh_usize_t size)
{
    (void)context;
    if (address < CNOR_TEST_DATA || address >= CNOR_TEST_RO || size > CNOR_TEST_RO - address)
    {
        return false;
    }
    memcpy(bytes + address - CNOR_TEST_DATA, data, size);
    return true;
}

/**
 * @brief Read from the input queue.
 * @param[in,out] context Queue.
 * @param[out] data Destination.
 * @param[in] capacity Destination size.
 * @param[out] size Delivered bytes.
 * @return Result of the queue.
 */
static cnor_console_reader_status_t
read_input(void *context, char *data, lh_usize_t capacity, lh_usize_t *size)
{
    return cnor_console_input_read(context, data, capacity, size);
}

/**
 * @brief Append bytes to the simulated terminal.
 * @param[in,out] context Terminal output.
 * @param[in] data Bytes.
 * @param[in] size Number of bytes.
 * @return false if the terminal is broken or full.
 */
static lh_bool_t
print(void *context, const char *data, lh_usize_t size)
{
    cnor_test_output_t *output = context;
    if (output->broken || size > sizeof(output->data) - output->size)
    {
        return false;
    }
    memcpy(output->data + output->size, data, size);
    output->size += size;
    return true;
}

/**
 * @brief Issue one console system call.
 * @param[in,out] console Permissions of the process.
 * @param[in] number Call number.
 * @param[in] first First argument.
 * @param[in] second Second argument.
 * @return Scalar result.
 */
static cnor_syscall_result_t
call(cnor_user_console_t *console, lh_u32_t number, lh_u32_t first, lh_u32_t second)
{
    cnor_syscall_request_t request = {number, first, second};
    return cnor_user_console_call(console, &request);
}

/**
 * @brief Repeat reading and waiting until something was received.
 * @param[in,out] context Waiting process.
 * @return Finished after input, blocked while there is none.
 */
static cnor_task_result_t
resume(void *context)
{
    cnor_test_task_t *task = context;
    ++task->intervals;
    for (;;)
    {
        cnor_syscall_result_t result =
            call(task->console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8);
        if (result.status != CNOR_SYSCALL_UNAVAILABLE)
        {
            task->received = result.value;
            return result.status == CNOR_SYSCALL_OK ? CNOR_TASK_FINISHED : CNOR_TASK_ERROR;
        }
        result = call(task->console, CNOR_USER_CONSOLE_WAIT, 0, 0);
        if (result.status != CNOR_SYSCALL_OK)
        {
            return CNOR_TASK_ERROR;
        }
        if (result.action == CNOR_SYSCALL_BLOCK)
        {
            return CNOR_TASK_BLOCKED;
        }
    }
}

/**
 * @brief Run the selected case.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_virtual_backend_t backend = {map, unmap, lookup, NULL};
    cnor_virtual_t space;
    lh_test_require(test, cnor_virtual_init(&space, CNOR_TEST_PAGE, &backend));
    cnor_process_page_t owned[] = {
        {0x1000, 0x9000, true}, {0x2000, 0xa000, true}, {0x3000, 0xb000, true}};
    cnor_process_pages_t pages = {0};
    pages.space = &space;
    pages.slots = owned;
    pages.count = sizeof(owned) / sizeof(owned[0]);
    pages.page_bytes = CNOR_TEST_PAGE;
    const cnor_user_memory_access_t access = {&pages, read_user, write_user, NULL};
    char queue[128];
    cnor_console_input_t input;
    cnor_test_output_t output = {0};
    cnor_event_t readable;
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[1];
    lh_test_require(test, cnor_console_input_init(&input, queue, sizeof(queue)) &&
                              cnor_event_init(&readable));
    lh_test_require(test, cnor_scheduler_init(&scheduler, slots, 1));
    const cnor_console_reader_t reader = {read_input, &input};
    const cnor_console_writer_t writer = {print, &output};
    cnor_user_console_t console = {&reader, &readable, &scheduler, &writer, &access};
    lh_test_require(test, cnor_user_console_valid(&console));
    if (!strcmp(selected, "invalid"))
    {
        cnor_user_console_t bad = console;
        lh_test_require(test, !cnor_user_console_valid(NULL));
        bad.access = NULL;
        lh_test_require(test, !cnor_user_console_valid(&bad));
        bad = console;
        bad.readable = NULL;
        lh_test_require(test, !cnor_user_console_valid(&bad));
        bad = console;
        bad.scheduler = NULL;
        lh_test_require(test, !cnor_user_console_valid(&bad));
        cnor_user_memory_access_t half = {&pages, read_user, NULL, NULL};
        bad = console;
        bad.access = &half;
        lh_test_require(test, !cnor_user_console_valid(&bad));
        /* Printing alone needs no way to write into the process. */
        bad.reader = NULL;
        lh_test_require(test, cnor_user_console_valid(&bad));
        half.read = NULL;
        lh_test_require(test, !cnor_user_console_valid(&bad));
        lh_test_require(test, cnor_user_console_call(&console, NULL).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, cnor_user_console_call(NULL, NULL).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_WRITE + 1u, 0, 0).status ==
                                  CNOR_SYSCALL_UNSUPPORTED);
    }
    else if (!strcmp(selected, "rights"))
    {
        lh_test_require(test, cnor_console_input_push(&input, 'a'));
        console.reader = NULL;
        lh_test_require(test, cnor_user_console_valid(&console));
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 1).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_WAIT, 0, 0).status == CNOR_SYSCALL_DENIED);
        console.reader = &reader;
        console.writer = NULL;
        lh_test_require(test, cnor_user_console_valid(&console));
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_DATA, 1).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, !output.size && cnor_console_input_ready(&input));
    }
    else if (!strcmp(selected, "read"))
    {
        lh_test_require(test, cnor_console_input_push(&input, 'o') &&
                                  cnor_console_input_push(&input, 'k'));
        /* The buffer crosses a page boundary. */
        lh_u32_t address = CNOR_TEST_DATA + CNOR_TEST_PAGE - 1u;
        cnor_syscall_result_t result = call(&console, CNOR_USER_CONSOLE_READ, address, 8);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && result.value == 2);
        lh_test_require(test, result.action == CNOR_SYSCALL_RETURN);
        lh_test_require(test, !memcmp(bytes + address - CNOR_TEST_DATA, "ok", 3));
    }
    else if (!strcmp(selected, "empty"))
    {
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 0).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_DATA, 0).status ==
                                  CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "lost"))
    {
        lh_test_require(test,
                        cnor_console_input_push(&input, 'a') && cnor_console_input_lose(&input));
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8).value == 1);
        cnor_syscall_result_t result = call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && !result.value);
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
    }
    else if (!strcmp(selected, "write"))
    {
        memcpy(bytes + CNOR_TEST_RO - CNOR_TEST_DATA, "text", 4);
        /* Constant text of a program lies in a read-only page. */
        cnor_syscall_result_t result = call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_RO, 4);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && result.value == 4);
        lh_test_require(test, output.size == 4 && !memcmp(output.data, "text", 4));
        output.broken = true;
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_RO, 4).status ==
                                  CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "chunk"))
    {
        for (unsigned i = 0; i < CNOR_USER_CONSOLE_CHUNK + 1u; ++i)
        {
            lh_test_require(test, cnor_console_input_push(&input, 'x'));
        }
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 1000).value ==
                                  CNOR_USER_CONSOLE_CHUNK);
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 1000).value == 1);
        lh_test_require(test, call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_DATA, 1000).value ==
                                  CNOR_USER_CONSOLE_CHUNK);
        lh_test_require(test, output.size == CNOR_USER_CONSOLE_CHUNK);
    }
    else if (!strcmp(selected, "bounds"))
    {
        const lh_u32_t closed[] = {0, CNOR_TEST_RO, CNOR_TEST_FOREIGN, UINT32_MAX,
                                   CNOR_TEST_RO - 1u};
        lh_test_require(test, cnor_console_input_push(&input, 'a'));
        for (lh_usize_t i = 0; i < sizeof(closed) / sizeof(closed[0]); ++i)
        {
            lh_test_require(test, call(&console, CNOR_USER_CONSOLE_READ, closed[i], 2).status ==
                                      CNOR_SYSCALL_DENIED);
        }
        /* No refused read has taken the byte. */
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_RO - 1u, 1).value == 1);
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_FOREIGN, 1).status ==
                            CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_FOREIGN - 1u, 2).status ==
                            CNOR_SYSCALL_DENIED);
        lh_test_require(test, !output.size);
    }
    else if (!strcmp(selected, "wait"))
    {
        cnor_test_task_t task = {&console, 0, 0};
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_WAIT, 1, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_WAIT, 0, 1).status == CNOR_SYSCALL_DENIED);
        /* Nobody runs, so nobody can wait. */
        lh_test_require(test,
                        call(&console, CNOR_USER_CONSOLE_WAIT, 0, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, cnor_scheduler_add(&scheduler, resume, &task));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        /* A notification without a byte sends the process back to sleep. */
        lh_test_require(test, cnor_scheduler_signal(&scheduler, &readable));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING &&
                                  !task.received);
        lh_test_require(test, cnor_console_input_push(&input, 'a') &&
                                  cnor_scheduler_signal(&scheduler, &readable));
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, task.received == 1 && task.intervals == 3 && bytes[0] == 'a');
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("user_console", "invalid", run_case),
    lh_test_entry_initializer("user_console", "rights", run_case),
    lh_test_entry_initializer("user_console", "read", run_case),
    lh_test_entry_initializer("user_console", "empty", run_case),
    lh_test_entry_initializer("user_console", "lost", run_case),
    lh_test_entry_initializer("user_console", "write", run_case),
    lh_test_entry_initializer("user_console", "chunk", run_case),
    lh_test_entry_initializer("user_console", "bounds", run_case),
    lh_test_entry_initializer("user_console", "wait", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
