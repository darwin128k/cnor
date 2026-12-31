/**
 * @file
 * @brief Hosted tests of reading, printing and waiting on the console from a process.
 */
#include "cnor/user/console.h"
#include "cnor/user/console/abi.h"
#include "cnor/console/input.h"
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
    size_t size;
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
    uint32_t received;
};
/**
 * @brief Alias for the waiting process.
 */
typedef struct cnor_test_task cnor_test_task_t;

/**
 * @brief Simulated memory of the process.
 */
static uint8_t bytes[CNOR_TEST_PAGE * 3u];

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
read_user(void *context, uint32_t address, uint8_t *data, size_t size)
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
write_user(void *context, uint32_t address, const uint8_t *data, size_t size)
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
read_input(void *context, char *data, size_t capacity, size_t *size)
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
print(void *context, const char *data, size_t size)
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
call(cnor_user_console_t *console, uint32_t number, uint32_t first, uint32_t second)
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
 * @param[in] argc Argument count.
 * @param[in] argv Name of the case.
 * @return Zero on success, one on a failed check, two for an unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    const char *name = argv[1];
    cnor_virtual_backend_t backend = {map, unmap, lookup, NULL};
    cnor_virtual_t space;
    CHECK(cnor_virtual_init(&space, CNOR_TEST_PAGE, &backend));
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
    CHECK(cnor_console_input_init(&input, queue, sizeof(queue)) && cnor_event_init(&readable));
    CHECK(cnor_scheduler_init(&scheduler, slots, 1));
    const cnor_console_reader_t reader = {read_input, &input};
    const cnor_console_writer_t writer = {print, &output};
    cnor_user_console_t console = {&reader, &readable, &scheduler, &writer, &access};
    CHECK(cnor_user_console_valid(&console));
    if (!strcmp(name, "invalid"))
    {
        cnor_user_console_t bad = console;
        CHECK(!cnor_user_console_valid(NULL));
        bad.access = NULL;
        CHECK(!cnor_user_console_valid(&bad));
        bad = console;
        bad.readable = NULL;
        CHECK(!cnor_user_console_valid(&bad));
        bad = console;
        bad.scheduler = NULL;
        CHECK(!cnor_user_console_valid(&bad));
        cnor_user_memory_access_t half = {&pages, read_user, NULL, NULL};
        bad = console;
        bad.access = &half;
        CHECK(!cnor_user_console_valid(&bad));
        /* Printing alone needs no way to write into the process. */
        bad.reader = NULL;
        CHECK(cnor_user_console_valid(&bad));
        half.read = NULL;
        CHECK(!cnor_user_console_valid(&bad));
        CHECK(cnor_user_console_call(&console, NULL).status == CNOR_SYSCALL_DENIED);
        CHECK(cnor_user_console_call(NULL, NULL).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&console, CNOR_USER_CONSOLE_WRITE + 1u, 0, 0).status ==
              CNOR_SYSCALL_UNSUPPORTED);
    }
    else if (!strcmp(name, "rights"))
    {
        CHECK(cnor_console_input_push(&input, 'a'));
        console.reader = NULL;
        CHECK(cnor_user_console_valid(&console));
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 1).status ==
              CNOR_SYSCALL_DENIED);
        CHECK(call(&console, CNOR_USER_CONSOLE_WAIT, 0, 0).status == CNOR_SYSCALL_DENIED);
        console.reader = &reader;
        console.writer = NULL;
        CHECK(cnor_user_console_valid(&console));
        CHECK(call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_DATA, 1).status ==
              CNOR_SYSCALL_DENIED);
        CHECK(!output.size && cnor_console_input_ready(&input));
    }
    else if (!strcmp(name, "read"))
    {
        CHECK(cnor_console_input_push(&input, 'o') && cnor_console_input_push(&input, 'k'));
        /* The buffer crosses a page boundary. */
        uint32_t address = CNOR_TEST_DATA + CNOR_TEST_PAGE - 1u;
        cnor_syscall_result_t result = call(&console, CNOR_USER_CONSOLE_READ, address, 8);
        CHECK(result.status == CNOR_SYSCALL_OK && result.value == 2);
        CHECK(result.action == CNOR_SYSCALL_RETURN);
        CHECK(!memcmp(bytes + address - CNOR_TEST_DATA, "ok", 3));
    }
    else if (!strcmp(name, "empty"))
    {
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8).status ==
              CNOR_SYSCALL_UNAVAILABLE);
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 0).status ==
              CNOR_SYSCALL_DENIED);
        CHECK(call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_DATA, 0).status ==
              CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(name, "lost"))
    {
        CHECK(cnor_console_input_push(&input, 'a') && cnor_console_input_lose(&input));
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8).value == 1);
        cnor_syscall_result_t result = call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8);
        CHECK(result.status == CNOR_SYSCALL_OK && !result.value);
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 8).status ==
              CNOR_SYSCALL_UNAVAILABLE);
    }
    else if (!strcmp(name, "write"))
    {
        memcpy(bytes + CNOR_TEST_RO - CNOR_TEST_DATA, "text", 4);
        /* Constant text of a program lies in a read-only page. */
        cnor_syscall_result_t result = call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_RO, 4);
        CHECK(result.status == CNOR_SYSCALL_OK && result.value == 4);
        CHECK(output.size == 4 && !memcmp(output.data, "text", 4));
        output.broken = true;
        CHECK(call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_RO, 4).status ==
              CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(name, "chunk"))
    {
        for (unsigned i = 0; i < CNOR_USER_CONSOLE_CHUNK + 1u; ++i)
        {
            CHECK(cnor_console_input_push(&input, 'x'));
        }
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 1000).value ==
              CNOR_USER_CONSOLE_CHUNK);
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_DATA, 1000).value == 1);
        CHECK(call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_DATA, 1000).value ==
              CNOR_USER_CONSOLE_CHUNK);
        CHECK(output.size == CNOR_USER_CONSOLE_CHUNK);
    }
    else if (!strcmp(name, "bounds"))
    {
        const uint32_t closed[] = {0, CNOR_TEST_RO, CNOR_TEST_FOREIGN, UINT32_MAX,
                                   CNOR_TEST_RO - 1u};
        CHECK(cnor_console_input_push(&input, 'a'));
        for (size_t i = 0; i < sizeof(closed) / sizeof(closed[0]); ++i)
        {
            CHECK(call(&console, CNOR_USER_CONSOLE_READ, closed[i], 2).status ==
                  CNOR_SYSCALL_DENIED);
        }
        /* No refused read has taken the byte. */
        CHECK(call(&console, CNOR_USER_CONSOLE_READ, CNOR_TEST_RO - 1u, 1).value == 1);
        CHECK(call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_FOREIGN, 1).status ==
              CNOR_SYSCALL_DENIED);
        CHECK(call(&console, CNOR_USER_CONSOLE_WRITE, CNOR_TEST_FOREIGN - 1u, 2).status ==
              CNOR_SYSCALL_DENIED);
        CHECK(!output.size);
    }
    else if (!strcmp(name, "wait"))
    {
        cnor_test_task_t task = {&console, 0, 0};
        CHECK(call(&console, CNOR_USER_CONSOLE_WAIT, 1, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(call(&console, CNOR_USER_CONSOLE_WAIT, 0, 1).status == CNOR_SYSCALL_DENIED);
        /* Nobody runs, so nobody can wait. */
        CHECK(call(&console, CNOR_USER_CONSOLE_WAIT, 0, 0).status == CNOR_SYSCALL_DENIED);
        CHECK(cnor_scheduler_add(&scheduler, resume, &task));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING);
        /* A notification without a byte sends the process back to sleep. */
        CHECK(cnor_scheduler_signal(&scheduler, &readable));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING && !task.received);
        CHECK(cnor_console_input_push(&input, 'a') && cnor_scheduler_signal(&scheduler, &readable));
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        CHECK(task.received == 1 && task.intervals == 3 && bytes[0] == 'a');
    }
    else
    {
        return 2;
    }
    return 0;
}
