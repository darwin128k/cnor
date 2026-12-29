/**
 * @file
 * @brief Test scalar user syscalls, private frames and kernel-mediated message transfer.
 */
#include "targets/qemu/memory/user.h"
#include "targets/qemu/memory/userlayout.h"
#include "targets/qemu/memory/layout.h"
#include "cnor/ipc.h"

/**
 * @brief Number of allocated frames: one shared code page, two private data pages.
 */
#ifndef CNOR_QEMU_USER_FRAMES
#    define CNOR_QEMU_USER_FRAMES 3u
#endif
/**
 * @brief One kernel-owned address and mailbox binding for the running process.
 */
struct cnor_qemu_caller
{
    /**
     * @brief Trusted sender and receiver identifier.
     */
    uint32_t id;
    /**
     * @brief Mailbox of the first process.
     */
    cnor_ipc_t *a;
    /**
     * @brief Mailbox of the second process.
     */
    cnor_ipc_t *b;
};
/**
 * @brief Alias for one trusted caller binding.
 */
typedef struct cnor_qemu_caller cnor_qemu_caller_t;

/**
 * @brief Exit the running user continuation.
 * @param[in,out] context Trusted caller state.
 * @param[in] request System call arguments.
 * @return Explicit exit with the user-supplied scalar code.
 */
static cnor_syscall_result_t
exit_call(void *context, const cnor_syscall_request_t *request)
{
    (void)context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_EXIT, CNOR_SYSCALL_OK, request->first};
    return result;
}

/**
 * @brief Resolve a requested mailbox identifier to a kernel-owned queue.
 * @param[in] caller Trusted caller binding.
 * @param[in] id Requested receiver identifier.
 * @return Borrowed mailbox, or NULL for unknown receiver.
 */
static cnor_ipc_t *
mailbox(const cnor_qemu_caller_t *caller, uint32_t id)
{
    return id == CNOR_QEMU_USER_A ? caller->a : id == CNOR_QEMU_USER_B ? caller->b : NULL;
}

/**
 * @brief Send a scalar using the actual running image's trusted identity.
 * @param[in,out] context Trusted caller binding.
 * @param[in] request Receiver and value supplied by user registers.
 * @return Status of delivery without blocking.
 */
static cnor_syscall_result_t
send_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_caller_t *caller = context;
    cnor_ipc_t *target = mailbox(caller, request->first);
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (target)
    {
        result.status = cnor_ipc_send(target, caller->id, request->second)
                            ? CNOR_SYSCALL_OK
                            : CNOR_SYSCALL_UNAVAILABLE;
    }
    return result;
}

/**
 * @brief Receive a scalar from the running image's own mailbox only.
 * @param[in,out] context Trusted caller binding.
 * @param[in] request Requested mailbox identifier.
 * @return Status and value or an explicit denial.
 */
static cnor_syscall_result_t
receive_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_caller_t *caller = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (request->first == caller->id)
    {
        cnor_ipc_message_t message;
        if (cnor_ipc_receive(mailbox(caller, caller->id), caller->id, &message))
        {
            result.status = CNOR_SYSCALL_OK;
            result.value = message.value;
        }
        else
        {
            result.status = CNOR_SYSCALL_UNAVAILABLE;
        }
    }
    return result;
}

/**
 * @brief Write a private user fixture word through flat physical addressing.
 * @param[in] frame Physical page base.
 * @param[in] offset Byte offset.
 * @param[in] value Word value.
 */
static void
write_word(uint64_t frame, size_t offset, uint32_t value)
{
    volatile uint32_t *word = (volatile uint32_t *)(uintptr_t)(frame + offset);
    *word = value;
}

/**
 * @brief Read one private user fixture word through flat physical addressing.
 * @param[in] frame Physical page base.
 * @param[in] offset Byte offset.
 * @return Current word value.
 */
static uint32_t
read_word(uint64_t frame, size_t offset)
{
    volatile uint32_t *word = (volatile uint32_t *)(uintptr_t)(frame + offset);
    return *word;
}

/**
 * @brief Run a user role which must exit explicitly with success.
 * @param[in,out] image Prepared user image.
 * @param[in,out] cpu Initialized selector.
 * @param[in,out] calls Initialized dispatcher.
 * @param[in] enter Native user entry.
 * @return true if the explicit user success code reaches the kernel.
 */
static bool
run_exit(cnor_process_image_t *image, cnor_space_t *cpu, cnor_syscall_t *calls,
         cnor_process_enter_fn_t enter)
{
    cnor_process_session_t session;
    return cnor_process_init(&session) && cnor_process_run(&session, cpu, image, calls, enter) &&
           session.outcome == CNOR_PROCESS_EXITED && session.exit_code == CNOR_QEMU_USER_SUCCESS;
}

/**
 * @brief Run a user access that must cause a real hardware fault.
 * @param[in,out] image Prepared user image.
 * @param[in,out] cpu Initialized selector.
 * @param[in,out] calls Initialized dispatcher.
 * @param[in] enter Native user entry.
 * @param[in] frame Private data frame to configure.
 * @param[in] role Fault-probe role.
 * @param[in] address Faulting virtual address.
 * @param[in] reason Expected hardware fault reason.
 * @return true only if the user continuation terminates with the expected fault.
 */
static bool
run_fault(cnor_process_image_t *image, cnor_space_t *cpu, cnor_syscall_t *calls,
          cnor_process_enter_fn_t enter, uint64_t frame, uint32_t role, uintptr_t address,
          cnor_exception_reason_t reason)
{
    cnor_process_session_t session;
    write_word(frame, CNOR_QEMU_USER_ROLE, role);
    write_word(frame, CNOR_QEMU_USER_FAULT_ADDRESS, address);
    return cnor_process_init(&session) && cnor_process_run(&session, cpu, image, calls, enter) &&
           session.outcome == CNOR_PROCESS_FAULTED && session.fault_address == address &&
           session.fault_reason == reason;
}

bool
cnor_qemu_user_probe(cnor_physical_t *physical, cnor_process_image_t *first,
                     cnor_process_image_t *second, cnor_space_select_fn_t select,
                     cnor_process_enter_fn_t enter, const uint8_t *code, size_t code_size,
                     uintptr_t kernel_address)
{
    if (!first || !second || !first->space || !second->space || first->native == second->native ||
        !code || !code_size || code_size > first->space->page_size ||
        first->space->page_size != second->space->page_size)
    {
        return false;
    }
    uint64_t frames[CNOR_QEMU_USER_FRAMES];
    size_t allocated = 0;
    while (allocated < CNOR_QEMU_USER_FRAMES &&
           cnor_physical_allocate(physical, &frames[allocated]))
    {
        ++allocated;
    }
    bool ok = allocated == CNOR_QEMU_USER_FRAMES;
    if (ok)
    {
        for (size_t i = 0; i < allocated; ++i)
        {
            volatile uint8_t *page = (volatile uint8_t *)(uintptr_t)frames[i];
            for (size_t j = 0; j < first->space->page_size; ++j)
            {
                page[j] = i == 0 && j < code_size ? code[j] : 0;
            }
        }
        cnor_space_t cpu = {0};
        cnor_ipc_t a, b;
        cnor_ipc_message_t slot_a, slot_b;
        cnor_qemu_caller_t caller_a = {CNOR_QEMU_USER_A, &a, &b};
        cnor_qemu_caller_t caller_b = {CNOR_QEMU_USER_B, &a, &b};
        const cnor_syscall_entry_t entries[] = {{CNOR_QEMU_USER_EXIT, exit_call},
                                                {CNOR_QEMU_USER_SEND, send_call},
                                                {CNOR_QEMU_USER_RECEIVE, receive_call}};
        cnor_syscall_t calls;
        ok = cnor_space_init(&cpu, select) && cnor_ipc_init(&a, CNOR_QEMU_USER_A, &slot_a, 1) &&
             cnor_ipc_init(&b, CNOR_QEMU_USER_B, &slot_b, 1) &&
             cnor_syscall_init(&calls, entries, sizeof(entries) / sizeof(entries[0])) &&
             cnor_virtual_map_user(first->space, CNOR_QEMU_USER_CODE, frames[0], false) &&
             cnor_virtual_map_user(second->space, CNOR_QEMU_USER_CODE, frames[0], false) &&
             cnor_virtual_map_user(first->space, CNOR_QEMU_USER_DATA, frames[1], true) &&
             cnor_virtual_map_user(second->space, CNOR_QEMU_USER_DATA, frames[2], true);
        first->entry = second->entry = CNOR_QEMU_USER_CODE;
        first->stack = second->stack = CNOR_QEMU_USER_DATA + first->space->page_size;
        first->context = &caller_a;
        second->context = &caller_b;
        write_word(frames[1], CNOR_QEMU_USER_ROLE, CNOR_QEMU_USER_A);
        write_word(frames[2], CNOR_QEMU_USER_ROLE, CNOR_QEMU_USER_B);
        write_word(frames[1], CNOR_QEMU_USER_PAYLOAD, CNOR_QEMU_MEMORY_PATTERN_FIRST);
        write_word(frames[2], CNOR_QEMU_USER_PAYLOAD, CNOR_QEMU_MEMORY_PATTERN_SECOND);
        ok = ok && run_exit(first, &cpu, &calls, enter) && run_exit(second, &cpu, &calls, enter) &&
             read_word(frames[2], CNOR_QEMU_USER_RECEIVED) == CNOR_QEMU_MEMORY_PATTERN_FIRST &&
             read_word(frames[1], CNOR_QEMU_USER_RECEIVED) == 0;
        if (cpu.active && !cnor_space_select(&cpu, NULL))
        {
            return false;
        }
        write_word(frames[1], CNOR_QEMU_USER_ROLE, CNOR_QEMU_USER_REPLY);
        ok = ok && run_exit(first, &cpu, &calls, enter) &&
             read_word(frames[1], CNOR_QEMU_USER_RECEIVED) == CNOR_QEMU_MEMORY_PATTERN_SECOND &&
             !a.count && !b.count &&
             run_fault(first, &cpu, &calls, enter, frames[1], CNOR_QEMU_USER_READ_FAULT,
                       kernel_address, CNOR_EXCEPTION_PROTECTION) &&
             run_fault(second, &cpu, &calls, enter, frames[2], CNOR_QEMU_USER_WRITE_FAULT,
                       CNOR_QEMU_USER_CODE, CNOR_EXCEPTION_PROTECTION) &&
             run_fault(second, &cpu, &calls, enter, frames[2], CNOR_QEMU_USER_EXEC_FAULT,
                       kernel_address, CNOR_EXCEPTION_PROTECTION) &&
             run_fault(first, &cpu, &calls, enter, frames[1], CNOR_QEMU_USER_READ_FAULT,
                       (uintptr_t)frames[2], CNOR_EXCEPTION_NOT_PRESENT);
        if (cpu.active && !cnor_space_select(&cpu, NULL))
        {
            return false;
        }
        bool ua = cnor_virtual_unmap(first->space, CNOR_QEMU_USER_CODE);
        bool ub = cnor_virtual_unmap(second->space, CNOR_QEMU_USER_CODE);
        bool da = cnor_virtual_unmap(first->space, CNOR_QEMU_USER_DATA);
        bool db = cnor_virtual_unmap(second->space, CNOR_QEMU_USER_DATA);
        ok = ok && ua && ub && da && db;
        first->context = NULL;
        second->context = NULL;
    }
    while (allocated)
    {
        ok = cnor_physical_release(physical, frames[--allocated]) && ok;
    }
    return ok;
}
