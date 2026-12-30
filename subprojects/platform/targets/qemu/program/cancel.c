/**
 * @file
 * @brief Cancel real blocked ELF continuations, with mailbox and alarm teardown.
 */
#include "targets/qemu/program/cancel.h"
#include "targets/qemu/program/image.h"
#include "targets/qemu/program/layout.h"
#include "cnor/process/instance.h"
#include "cnor/ipc/channel.h"
#include "cnor/task/sleep.h"
#include "cnor/time/deadline.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Trusted notification owner of one test process.
 */
struct cnor_qemu_cancel_caller
{
    /**
     * @brief Trusted native role.
     */
    cnor_uint32_t role;
    /**
     * @brief Borrowed scheduler and queue.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Optional mailbox for the first process.
     */
    cnor_ipc_channel_t *channel;
    /**
     * @brief Optional deadline sleep for the second process.
     */
    cnor_sleep_t *sleep;
    /**
     * @brief Private frame ownership.
     */
    cnor_process_pages_t *pages;
    /**
     * @brief Number of completed detach transitions.
     */
    unsigned detached;
    /**
     * @brief Number of completed native returns.
     */
    unsigned returned;
};
/**
 * @brief Alias for one trusted cancellation binding.
 */
typedef struct cnor_qemu_cancel_caller cnor_qemu_cancel_caller_t;

/**
 * @brief Handle entry role, one blocking wait or exit.
 * @param[in,out] context Trusted cancellation binding.
 * @param[in] request Untrusted scalar request.
 * @return Normalized syscall result.
 */
static cnor_syscall_result_t
call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_cancel_caller_t *caller = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_OK, 0};
    if (request->number == CNOR_QEMU_PROGRAM_ROLE)
    {
        result.value = caller->role;
    }
    else if (request->number == CNOR_QEMU_PROGRAM_EXIT)
    {
        result.action = CNOR_SYSCALL_EXIT;
        result.value = request->first;
    }
    else if (request->number == CNOR_QEMU_PROGRAM_YIELD &&
             caller->role == CNOR_QEMU_PROGRAM_SUSPEND)
    {
        result.action = CNOR_SYSCALL_YIELD;
    }
    else if (request->number == CNOR_QEMU_PROGRAM_WAIT)
    {
        cnor_scheduler_wait_result_t wait = CNOR_WAIT_ERROR;
        if (caller->role == CNOR_QEMU_PROGRAM_WAIT_IPC)
        {
            wait = cnor_ipc_channel_wait(caller->channel, caller->role);
        }
        else if (caller->role == CNOR_QEMU_PROGRAM_WAIT_SLEEP &&
                 cnor_sleep_arm(caller->sleep, CNOR_QEMU_PROGRAM_CANCEL_TICKS))
        {
            wait = cnor_scheduler_wait(caller->scheduler, &caller->sleep->event);
        }
        if (wait == CNOR_WAIT_BLOCKED)
        {
            result.action = CNOR_SYSCALL_BLOCK;
        }
        else
        {
            result.status = CNOR_SYSCALL_DENIED;
        }
    }
    else
    {
        result.status = CNOR_SYSCALL_UNSUPPORTED;
    }
    return result;
}

/**
 * @brief Remove notification sources while private frames still belong to this process.
 * @param[in,out] context Trusted cancellation binding.
 * @param[in] image Inactive terminal image.
 * @return true only after notification cleanup.
 */
static cnor_bool_t
detach(void *context, const cnor_process_image_t *image)
{
    cnor_qemu_cancel_caller_t *caller = context;
    cnor_virtual_mapping_t mapping;
    if (!caller->pages->count || !cnor_virtual_lookup(image->space, image->entry, &mapping))
    {
        return CNOR_FALSE;
    }
    if (caller->role == CNOR_QEMU_PROGRAM_WAIT_IPC &&
        !cnor_ipc_channel_close(caller->channel, caller->role))
    {
        return CNOR_FALSE;
    }
    if (caller->role == CNOR_QEMU_PROGRAM_WAIT_SLEEP && !cnor_sleep_cancel(caller->sleep))
    {
        return CNOR_FALSE;
    }
    ++caller->detached;
    return CNOR_TRUE;
}

/**
 * @brief Return the native lease after frame and notification cleanup.
 * @param[in,out] context Trusted cancellation binding.
 * @param[in] image Inactive terminal image.
 * @return true after checking that the loader's entry is unmapped.
 */
static cnor_bool_t
reclaim(void *context, const cnor_process_image_t *image)
{
    cnor_qemu_cancel_caller_t *caller = context;
    cnor_virtual_mapping_t mapping;
    if (caller->pages->count || caller->returned >= caller->detached ||
        cnor_virtual_lookup(image->space, image->entry, &mapping))
    {
        return CNOR_FALSE;
    }
    ++caller->returned;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_qemu_program_cancel_probe(cnor_physical_t *physical, const cnor_process_image_t *first,
                               const cnor_process_image_t *second, cnor_space_select_fn_t select,
                               cnor_process_enter_fn_t enter, cnor_uint16_t machine,
                               cnor_uint32_t alignment)
{
    cnor_process_page_t storage_a[CNOR_QEMU_PROGRAM_PAGES], storage_b[CNOR_QEMU_PROGRAM_PAGES];
    cnor_process_pages_t a, b;
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[CNOR_QEMU_PROGRAM_INSTANCES];
    cnor_deadline_queue_t queue;
    cnor_deadline_slot_t alarm;
    cnor_sleep_t sleep;
    cnor_ipc_channel_t channel;
    cnor_ipc_message_t message;
    cnor_space_t cpu;
    cnor_syscall_t calls;
    const cnor_syscall_entry_t entries[] = {{CNOR_QEMU_PROGRAM_ROLE, call},
                                            {CNOR_QEMU_PROGRAM_WAIT, call},
                                            {CNOR_QEMU_PROGRAM_YIELD, call},
                                            {CNOR_QEMU_PROGRAM_EXIT, call}};
    if (!first || !second || first->native == second->native ||
        !cnor_process_pages_init(&a, physical, first->space, storage_a, CNOR_QEMU_PROGRAM_PAGES,
                                 cnor_qemu_program_fill, CNOR_NULL) ||
        !cnor_process_pages_init(&b, physical, second->space, storage_b, CNOR_QEMU_PROGRAM_PAGES,
                                 cnor_qemu_program_fill, CNOR_NULL) ||
        !cnor_scheduler_init(&scheduler, slots, CNOR_QEMU_PROGRAM_INSTANCES) ||
        !cnor_deadline_init(&queue, &alarm, 1, 0) || !cnor_sleep_init(&sleep, &queue, &scheduler) ||
        !cnor_ipc_channel_init(&channel, &scheduler, CNOR_QEMU_PROGRAM_WAIT_IPC, &message, 1) ||
        !cnor_space_init(&cpu, select) ||
        !cnor_syscall_init(&calls, entries, sizeof(entries) / sizeof(entries[0])))
    {
        return CNOR_FALSE;
    }

    cnor_qemu_cancel_caller_t caller_a = {
        CNOR_QEMU_PROGRAM_WAIT_IPC, &scheduler, &channel, CNOR_NULL, &a, 0, 0};
    cnor_qemu_cancel_caller_t caller_b = {
        CNOR_QEMU_PROGRAM_WAIT_SLEEP, &scheduler, CNOR_NULL, &sleep, &b, 0, 0};
    cnor_process_image_t image_a, image_b;
    cnor_process_instance_t process_a, process_b;
    cnor_process_instance_config_t config_a = {&cpu, &calls, enter, 0, reclaim, &caller_a, detach};
    cnor_process_instance_config_t config_b = {&cpu, &calls, enter, 0, reclaim, &caller_b, detach};

    if (!cnor_qemu_program_load(&a, first, machine, alignment, &caller_a, &image_a) ||
        !cnor_qemu_program_load(&b, second, machine, alignment, &caller_b, &image_b) ||
        !cnor_process_instance_init(&process_a, &a, &image_a, &config_a) ||
        !cnor_process_instance_init(&process_b, &b, &image_b, &config_b) ||
        !cnor_process_instance_register(&process_a, &scheduler) ||
        !cnor_process_instance_register(&process_b, &scheduler))
    {
        (void)cnor_process_pages_release(&a);
        (void)cnor_process_pages_release(&b);
        return CNOR_FALSE;
    }

    cnor_uint64_t expected[CNOR_QEMU_PROGRAM_PAGES * CNOR_QEMU_PROGRAM_INSTANCES];
    cnor_size_t count_a = a.count, count = 0;
    for (cnor_size_t i = 0; i < a.count; ++i)
    {
        expected[count++] = a.slots[i].physical;
    }
    for (cnor_size_t i = 0; i < b.count; ++i)
    {
        expected[count++] = b.slots[i].physical;
    }
    if (cnor_scheduler_step(&scheduler) != CNOR_SCHEDULER_PROGRESS ||
        cnor_scheduler_step(&scheduler) != CNOR_SCHEDULER_PROGRESS ||
        cnor_scheduler_step(&scheduler) != CNOR_SCHEDULER_WAITING || cpu.active ||
        cnor_process_instance_session(&process_a)->outcome != CNOR_PROCESS_BLOCKED ||
        cnor_process_instance_session(&process_b)->outcome != CNOR_PROCESS_BLOCKED ||
        !cnor_scheduler_has_waiter(&scheduler, &channel.event) ||
        !cnor_scheduler_has_waiter(&scheduler, &sleep.event) || !sleep.armed ||
        !cnor_process_instance_cancel(&process_a) ||
        cnor_process_instance_session(&process_a)->outcome != CNOR_PROCESS_CANCELLED || a.count ||
        caller_a.detached != 1u || caller_a.returned != 1u ||
        cnor_ipc_channel_send(&channel, CNOR_QEMU_PROGRAM_WAIT_SLEEP, 42) ||
        cnor_scheduler_step(&scheduler) != CNOR_SCHEDULER_WAITING)
    {
        return CNOR_FALSE;
    }
    /* Use the removed slot and returned native lease for a new executable,
     * while the second original process is still waiting on its own event. */
    caller_a.role = CNOR_QEMU_PROGRAM_SUSPEND;
    if (!cnor_qemu_program_load(&a, first, machine, alignment, &caller_a, &image_a) ||
        a.count != count_a || !cnor_process_instance_init(&process_a, &a, &image_a, &config_a) ||
        !cnor_process_instance_register(&process_a, &scheduler) ||
        cnor_scheduler_step(&scheduler) != CNOR_SCHEDULER_PROGRESS ||
        cnor_process_instance_session(&process_a)->outcome != CNOR_PROCESS_SUSPENDED ||
        !cnor_process_instance_cancel(&process_a) ||
        cnor_process_instance_session(&process_a)->outcome != CNOR_PROCESS_CANCELLED || a.count ||
        caller_a.detached != 2u || caller_a.returned != 2u)
    {
        return CNOR_FALSE;
    }
    caller_a.role = CNOR_QEMU_PROGRAM_EXIT_ONLY;
    if (!cnor_qemu_program_load(&a, first, machine, alignment, &caller_a, &image_a) ||
        a.count != count_a)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count_a; ++i)
    {
        if (a.slots[i].physical != expected[i])
        {
            return CNOR_FALSE;
        }
    }
    if (!cnor_process_instance_init(&process_a, &a, &image_a, &config_a) ||
        !cnor_process_instance_register(&process_a, &scheduler) ||
        cnor_scheduler_step(&scheduler) != CNOR_SCHEDULER_PROGRESS ||
        cnor_process_instance_session(&process_a)->outcome != CNOR_PROCESS_EXITED ||
        cnor_process_instance_session(&process_a)->exit_code != CNOR_QEMU_PROGRAM_SUCCESS ||
        !cnor_process_instance_unregister(&process_a) || a.count || caller_a.detached != 3u ||
        caller_a.returned != 3u || !cnor_process_instance_cancel(&process_b) ||
        cnor_process_instance_session(&process_b)->outcome != CNOR_PROCESS_CANCELLED || b.count ||
        caller_b.detached != 1u || caller_b.returned != 1u || alarm.handler ||
        !cnor_deadline_advance(&queue, CNOR_QEMU_PROGRAM_CANCEL_TICKS) || sleep.event.pending ||
        sleep.delivered || cnor_scheduler_step(&scheduler) != CNOR_SCHEDULER_IDLE ||
        cnor_process_instance_resume(&process_b) != CNOR_TASK_ERROR || cpu.active)
    {
        return CNOR_FALSE;
    }
    return cnor_qemu_program_reuse(physical, expected, count);
}
