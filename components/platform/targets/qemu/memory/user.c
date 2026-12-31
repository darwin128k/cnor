/**
 * @file
 * @brief Test scalar user syscalls, private frames and kernel-mediated message transfer.
 */
#include "targets/qemu/memory/user.h"
#include "targets/qemu/memory/userlayout.h"
#include "targets/qemu/memory/layout.h"
#include "cnor/ipc/channel.h"
#include "cnor/process/task.h"
#include "cnor/process/preempt.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief One shared code page, two private data pages and one rendezvous page.
 */
#ifndef CNOR_QEMU_USER_FRAMES
#    define CNOR_QEMU_USER_FRAMES 4u

#endif /* CNOR_QEMU_USER_FRAMES */
/**
 * @brief Timer notifications per preemptible user interval.
 */
#ifndef CNOR_QEMU_USER_QUANTUM
#    define CNOR_QEMU_USER_QUANTUM 2u

#endif /* CNOR_QEMU_USER_QUANTUM */
/**
 * @brief Maximum scheduler intervals for the non-yielding rendezvous.
 */
#ifndef CNOR_QEMU_USER_INTERVAL_LIMIT
#    define CNOR_QEMU_USER_INTERVAL_LIMIT 64u

#endif /* CNOR_QEMU_USER_INTERVAL_LIMIT */
/**
 * @brief One kernel-owned address and mailbox binding for the running process.
 */
struct cnor_qemu_caller
{
    /**
     * @brief Trusted sender and receiver identifier.
     */
    lh_uint32_t id;
    /**
     * @brief Mailbox of the first process.
     */
    cnor_ipc_channel_t *a;
    /**
     * @brief Mailbox of the second process.
     */
    cnor_ipc_channel_t *b;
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
static cnor_ipc_channel_t *
mailbox(const cnor_qemu_caller_t *caller, lh_uint32_t id)
{
    return id == CNOR_QEMU_USER_A ? caller->a : id == CNOR_QEMU_USER_B ? caller->b : LH_NULL;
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
    cnor_ipc_channel_t *target = mailbox(caller, request->first);
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (target)
    {
        result.status = cnor_ipc_channel_send(target, caller->id, request->second)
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
        if (cnor_ipc_channel_receive(mailbox(caller, caller->id), caller->id, &message))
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
 * @brief Suspend the user process without ending its lifetime.
 * @param[in,out] context Trusted caller state.
 * @param[in] request Scalar arguments, ignored.
 * @return Successful yield disposition.
 */
static cnor_syscall_result_t
yield_call(void *context, const cnor_syscall_request_t *request)
{
    (void)context;
    (void)request;
    cnor_syscall_result_t result = {CNOR_SYSCALL_YIELD, CNOR_SYSCALL_OK, 0};
    return result;
}

/**
 * @brief Wait for the caller's own mailbox to become readable.
 * @param[in,out] context Trusted caller binding.
 * @param[in] request Requested mailbox identifier.
 * @return Success, a registered blocking disposition, or denial.
 */
static cnor_syscall_result_t
wait_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_caller_t *caller = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (request->first == caller->id)
    {
        cnor_scheduler_wait_result_t wait =
            cnor_ipc_channel_wait(mailbox(caller, caller->id), caller->id);
        if (wait != CNOR_WAIT_ERROR)
        {
            result.status = CNOR_SYSCALL_OK;
            result.action = wait == CNOR_WAIT_BLOCKED ? CNOR_SYSCALL_BLOCK : CNOR_SYSCALL_RETURN;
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
write_word(lh_uint64_t frame, lh_size_t offset, lh_uint32_t value)
{
    volatile lh_uint32_t *word = (volatile lh_uint32_t *)(lh_uintptr_t)(frame + offset);
    *word = value;
}

/**
 * @brief Read one private user fixture word through flat physical addressing.
 * @param[in] frame Physical page base.
 * @param[in] offset Byte offset.
 * @return Current word value.
 */
static lh_uint32_t
read_word(lh_uint64_t frame, lh_size_t offset)
{
    volatile lh_uint32_t *word = (volatile lh_uint32_t *)(lh_uintptr_t)(frame + offset);
    return *word;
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
static lh_bool_t
run_fault(cnor_process_image_t *image, cnor_space_t *cpu, cnor_syscall_t *calls,
          cnor_process_enter_fn_t enter, lh_uint64_t frame, lh_uint32_t role, lh_uintptr_t address,
          cnor_exception_reason_t reason)
{
    cnor_process_session_t session;
    write_word(frame, CNOR_QEMU_USER_ROLE, role);
    write_word(frame, CNOR_QEMU_USER_FAULT_ADDRESS, address);
    return cnor_process_init(&session) && cnor_process_run(&session, cpu, image, calls, enter) &&
           session.outcome == CNOR_PROCESS_FAULTED && session.fault_address == address &&
           session.fault_reason == reason;
}

/**
 * @brief Run two non-yielding user continuations through real timer preemption.
 * @param[in,out] first Prepared first image.
 * @param[in,out] second Prepared second image.
 * @param[in,out] cpu Initialized selector.
 * @param[in,out] calls Initialized dispatcher.
 * @param[in] enter Native user entry.
 * @param[in] frame_a First private data page.
 * @param[in] frame_b Second private data page.
 * @param[in] shared Explicitly shared, zeroed rendezvous page.
 * @return true when each process is interrupted and both exit after the rendezvous.
 */
static lh_bool_t
preempt_probe(cnor_process_image_t *first, cnor_process_image_t *second, cnor_space_t *cpu,
              cnor_syscall_t *calls, cnor_process_enter_fn_t enter, lh_uint64_t frame_a,
              lh_uint64_t frame_b, lh_uint64_t shared)
{
    if (!cnor_virtual_map_user(first->space, CNOR_QEMU_USER_SHARED, shared, LH_TRUE))
    {
        return LH_FALSE;
    }
    if (!cnor_virtual_map_user(second->space, CNOR_QEMU_USER_SHARED, shared, LH_TRUE))
    {
        (void)cnor_virtual_unmap(first->space, CNOR_QEMU_USER_SHARED);
        return LH_FALSE;
    }
    write_word(frame_a, CNOR_QEMU_USER_ROLE, CNOR_QEMU_USER_BUSY_A);
    write_word(frame_b, CNOR_QEMU_USER_ROLE, CNOR_QEMU_USER_BUSY_B);
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[2];
    cnor_process_preempt_t a, b;
    lh_bool_t ok =
        cnor_scheduler_init(&scheduler, slots, 2) &&
        cnor_process_preempt_init(&a, cpu, first, calls, enter, CNOR_QEMU_USER_QUANTUM) &&
        cnor_process_preempt_init(&b, cpu, second, calls, enter, CNOR_QEMU_USER_QUANTUM) &&
        cnor_scheduler_add(&scheduler, cnor_process_preempt_resume, &a) &&
        cnor_scheduler_add(&scheduler, cnor_process_preempt_resume, &b);
    cnor_scheduler_result_t result = CNOR_SCHEDULER_PROGRESS;
    for (lh_size_t i = 0;
         ok && i < CNOR_QEMU_USER_INTERVAL_LIMIT && result == CNOR_SCHEDULER_PROGRESS; ++i)
    {
        result = cnor_scheduler_step(&scheduler);
        ok = !cpu->active;
    }
    ok = ok && result == CNOR_SCHEDULER_IDLE && a.preemptions && b.preemptions &&
         a.task.session.outcome == CNOR_PROCESS_EXITED &&
         b.task.session.outcome == CNOR_PROCESS_EXITED &&
         a.task.session.exit_code == CNOR_QEMU_USER_SUCCESS &&
         b.task.session.exit_code == CNOR_QEMU_USER_SUCCESS &&
         read_word(shared, CNOR_QEMU_USER_FLAG_A) == CNOR_QEMU_USER_PHASE_TWO &&
         read_word(shared, CNOR_QEMU_USER_FLAG_B) == CNOR_QEMU_USER_PHASE_TWO;
    lh_bool_t ua = cnor_virtual_unmap(first->space, CNOR_QEMU_USER_SHARED);
    lh_bool_t ub = cnor_virtual_unmap(second->space, CNOR_QEMU_USER_SHARED);
    return ok && ua && ub;
}

lh_bool_t
cnor_qemu_user_probe(cnor_physical_t *physical, cnor_process_image_t *first,
                     cnor_process_image_t *second, cnor_space_select_fn_t select,
                     cnor_process_enter_fn_t enter, const lh_uint8_t *code, lh_size_t code_size,
                     lh_uintptr_t kernel_address)
{
    if (!first || !second || !first->space || !second->space || first->native == second->native ||
        !code || !code_size || code_size > first->space->page_size ||
        first->space->page_size != second->space->page_size)
    {
        return LH_FALSE;
    }
    lh_uint64_t frames[CNOR_QEMU_USER_FRAMES];
    lh_size_t allocated = 0;
    while (allocated < CNOR_QEMU_USER_FRAMES &&
           cnor_physical_allocate(physical, &frames[allocated]))
    {
        ++allocated;
    }
    lh_bool_t ok = allocated == CNOR_QEMU_USER_FRAMES;
    if (ok)
    {
        for (lh_size_t i = 0; i < allocated; ++i)
        {
            volatile lh_uint8_t *page = (volatile lh_uint8_t *)(lh_uintptr_t)frames[i];
            for (lh_size_t j = 0; j < first->space->page_size; ++j)
            {
                page[j] = i == 0 && j < code_size ? code[j] : 0;
            }
        }
        cnor_space_t cpu = {0};
        cnor_ipc_channel_t a, b;
        cnor_ipc_message_t slot_a, slot_b;
        cnor_scheduler_t scheduler;
        cnor_task_slot_t slots[2];
        cnor_process_task_t task_a, task_b;
        cnor_qemu_caller_t caller_a = {CNOR_QEMU_USER_A, &a, &b};
        cnor_qemu_caller_t caller_b = {CNOR_QEMU_USER_B, &a, &b};
        const cnor_syscall_entry_t entries[] = {{CNOR_QEMU_USER_EXIT, exit_call},
                                                {CNOR_QEMU_USER_SEND, send_call},
                                                {CNOR_QEMU_USER_RECEIVE, receive_call},
                                                {CNOR_QEMU_USER_YIELD, yield_call},
                                                {CNOR_QEMU_USER_WAIT, wait_call}};
        cnor_syscall_t calls;
        ok = cnor_space_init(&cpu, select) && cnor_scheduler_init(&scheduler, slots, 2) &&
             cnor_ipc_channel_init(&a, &scheduler, CNOR_QEMU_USER_A, &slot_a, 1) &&
             cnor_ipc_channel_init(&b, &scheduler, CNOR_QEMU_USER_B, &slot_b, 1) &&
             cnor_syscall_init(&calls, entries, sizeof(entries) / sizeof(entries[0])) &&
             cnor_virtual_map_user(first->space, CNOR_QEMU_USER_CODE, frames[0], LH_FALSE) &&
             cnor_virtual_map_user(second->space, CNOR_QEMU_USER_CODE, frames[0], LH_FALSE) &&
             cnor_virtual_map_user(first->space, CNOR_QEMU_USER_DATA, frames[1], LH_TRUE) &&
             cnor_virtual_map_user(second->space, CNOR_QEMU_USER_DATA, frames[2], LH_TRUE);
        first->entry = second->entry = CNOR_QEMU_USER_CODE;
        first->stack = second->stack = CNOR_QEMU_USER_DATA + first->space->page_size;
        first->context = &caller_a;
        second->context = &caller_b;
        write_word(frames[1], CNOR_QEMU_USER_ROLE, CNOR_QEMU_USER_A);
        write_word(frames[2], CNOR_QEMU_USER_ROLE, CNOR_QEMU_USER_B);
        write_word(frames[1], CNOR_QEMU_USER_PAYLOAD, CNOR_QEMU_MEMORY_PATTERN_FIRST);
        write_word(frames[2], CNOR_QEMU_USER_PAYLOAD, CNOR_QEMU_MEMORY_PATTERN_SECOND);
        ok = ok && cnor_process_task_init(&task_a, &cpu, first, &calls, enter) &&
             cnor_process_task_init(&task_b, &cpu, second, &calls, enter) &&
             cnor_scheduler_add(&scheduler, cnor_process_task_resume, &task_a) &&
             cnor_scheduler_add(&scheduler, cnor_process_task_resume, &task_b) &&
             cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
             slots[0].status == CNOR_TASK_WAITING && !cpu.active &&
             task_a.session.outcome == CNOR_PROCESS_BLOCKED &&
             cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
             slots[0].status == CNOR_TASK_READY && slots[1].status == CNOR_TASK_READY &&
             task_b.session.outcome == CNOR_PROCESS_SUSPENDED && !cpu.active &&
             cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
             task_a.session.outcome == CNOR_PROCESS_EXITED && !cpu.active &&
             cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
             task_b.session.outcome == CNOR_PROCESS_EXITED && !cpu.active &&
             cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
             task_a.session.exit_code == CNOR_QEMU_USER_SUCCESS &&
             task_b.session.exit_code == CNOR_QEMU_USER_SUCCESS &&
             read_word(frames[2], CNOR_QEMU_USER_RECEIVED) == CNOR_QEMU_MEMORY_PATTERN_FIRST &&
             read_word(frames[1], CNOR_QEMU_USER_RECEIVED) == CNOR_QEMU_MEMORY_PATTERN_SECOND &&
             !a.mailbox.count && !b.mailbox.count &&
             run_fault(first, &cpu, &calls, enter, frames[1], CNOR_QEMU_USER_READ_FAULT,
                       kernel_address, CNOR_EXCEPTION_PROTECTION) &&
             run_fault(second, &cpu, &calls, enter, frames[2], CNOR_QEMU_USER_WRITE_FAULT,
                       CNOR_QEMU_USER_CODE, CNOR_EXCEPTION_PROTECTION) &&
             run_fault(second, &cpu, &calls, enter, frames[2], CNOR_QEMU_USER_EXEC_FAULT,
                       kernel_address, CNOR_EXCEPTION_PROTECTION) &&
             run_fault(first, &cpu, &calls, enter, frames[1], CNOR_QEMU_USER_READ_FAULT,
                       (lh_uintptr_t)frames[2], CNOR_EXCEPTION_NOT_PRESENT) &&
             preempt_probe(first, second, &cpu, &calls, enter, frames[1], frames[2], frames[3]);
        if (cpu.active && !cnor_space_select(&cpu, LH_NULL))
        {
            return LH_FALSE;
        }
        lh_bool_t ua = cnor_virtual_unmap(first->space, CNOR_QEMU_USER_CODE);
        lh_bool_t ub = cnor_virtual_unmap(second->space, CNOR_QEMU_USER_CODE);
        lh_bool_t da = cnor_virtual_unmap(first->space, CNOR_QEMU_USER_DATA);
        lh_bool_t db = cnor_virtual_unmap(second->space, CNOR_QEMU_USER_DATA);
        ok = ok && ua && ub && da && db;
        first->context = LH_NULL;
        second->context = LH_NULL;
    }
    while (allocated)
    {
        ok = cnor_physical_release(physical, frames[--allocated]) && ok;
    }
    return ok;
}
