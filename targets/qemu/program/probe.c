/**
 * @file
 * @brief Execute two actual ELF32 images through the loader and managed scheduler.
 */
#include "targets/qemu/program/probe.h"
#include "targets/qemu/program/layout.h"
#include "cnor/process/load.h"
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "cnor/elf32/layout.h"

/**
 * @brief Maximum private frames per test process.
 */
#ifndef CNOR_QEMU_PROGRAM_PAGES
#    define CNOR_QEMU_PROGRAM_PAGES 8u
#endif
/**
 * @brief Maximum scheduler intervals for the rendezvous.
 */
#ifndef CNOR_QEMU_PROGRAM_STEPS
#    define CNOR_QEMU_PROGRAM_STEPS 64u
#endif
/**
 * @brief Actual timer deliveries per interval.
 */
#ifndef CNOR_QEMU_PROGRAM_QUANTUM
#    define CNOR_QEMU_PROGRAM_QUANTUM 2u
#endif
/**
 * @brief Complete independently linked ELF byte range.
 */
extern uint8_t cnor_qemu_program_elf[];
/**
 * @brief Exclusive end of ELF file bytes.
 */
extern uint8_t cnor_qemu_program_elf_end[];

/**
 * @brief Two trusted rendezvous words, not mapped into either user space.
 */
struct cnor_qemu_program_shared
{
    /**
     * @brief First process phase.
     */
    uint32_t first;
    /**
     * @brief Second process phase.
     */
    uint32_t second;
};
/**
 * @brief Alias for trusted probe coordination.
 */
typedef struct cnor_qemu_program_shared cnor_qemu_program_shared_t;

/**
 * @brief Trusted caller and native-storage lease for one loaded process.
 */
struct cnor_qemu_program_caller
{
    /**
     * @brief Nonzero trusted process identifier.
     */
    uint32_t role;
    /**
     * @brief Shared kernel-only coordination.
     */
    cnor_qemu_program_shared_t *shared;
    /**
     * @brief Owned private pages, tracked until terminal reclamation.
     */
    cnor_process_pages_t *pages;
    /**
     * @brief Native root/continuation lease returned after private mappings.
     */
    bool returned;
};
/**
 * @brief Alias for trusted process binding.
 */
typedef struct cnor_qemu_program_caller cnor_qemu_program_caller_t;

/**
 * @brief Initialize all bytes of an owned physical frame while addressing is flat.
 * @param[in,out] context Unused flat board context.
 * @param[in] physical Owned frame base.
 * @param[in] page_bytes Frame length in bytes.
 * @param[in] offset Initialized byte offset.
 * @param[in] source Borrowed file bytes, NULL when count is zero.
 * @param[in] count Number of bytes to copy.
 * @return true after all bytes were initialized.
 */
static bool
fill(void *context, uint64_t physical, size_t page_bytes, size_t offset, const uint8_t *source,
     size_t count)
{
    (void)context;
    if (physical > UINTPTR_MAX || page_bytes - 1u > UINTPTR_MAX - physical || offset > page_bytes ||
        count > page_bytes - offset || (count && !source))
    {
        return false;
    }
    volatile uint8_t *frame = (volatile uint8_t *)(uintptr_t)physical;
    for (size_t i = 0; i < page_bytes; ++i)
    {
        frame[i] = 0;
    }
    for (size_t i = 0; i < count; ++i)
    {
        frame[offset + i] = source[i];
    }
    return true;
}

/**
 * @brief Handle trusted program identity, rendezvous and termination operations.
 * @param[in,out] context Trusted caller binding.
 * @param[in] request Untrusted scalar request.
 * @return Normalized syscall status and value.
 */
static cnor_syscall_result_t
call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_program_caller_t *caller = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_OK, 0};
    uint32_t *own = caller->role == CNOR_QEMU_PROGRAM_PRIMARY ? &caller->shared->first
                                                              : &caller->shared->second;
    uint32_t *peer = caller->role == CNOR_QEMU_PROGRAM_PRIMARY ? &caller->shared->second
                                                               : &caller->shared->first;
    switch (request->number)
    {
    case CNOR_QEMU_PROGRAM_ROLE:
        result.value = caller->role;
        break;
    case CNOR_QEMU_PROGRAM_PHASE:
        if (request->first != *own + 1u || request->first > CNOR_QEMU_PROGRAM_PHASE_TWO)
        {
            result.status = CNOR_SYSCALL_DENIED;
        }
        else
        {
            *own = request->first;
        }
        break;
    case CNOR_QEMU_PROGRAM_PEER:
        result.value = *peer;
        break;
    case CNOR_QEMU_PROGRAM_EXIT:
        result.action = CNOR_SYSCALL_EXIT;
        result.value = request->first;
        break;
    default:
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        break;
    }
    return result;
}

/**
 * @brief Return the board's native storage lease after private page cleanup.
 * @param[in,out] context Trusted process binding.
 * @param[in] image Inactive image whose private frames have been released.
 * @return true with all required user mappings absent.
 */
static bool
reclaim(void *context, const cnor_process_image_t *image)
{
    cnor_qemu_program_caller_t *caller = context;
    cnor_virtual_mapping_t ignored;
    if (caller->returned || caller->pages->count ||
        cnor_virtual_lookup(image->space, CNOR_QEMU_PROGRAM_CODE, &ignored) ||
        cnor_virtual_lookup(image->space, CNOR_QEMU_PROGRAM_DATA, &ignored) ||
        cnor_virtual_lookup(image->space, CNOR_QEMU_PROGRAM_STACK, &ignored))
    {
        return false;
    }
    caller->returned = true;
    return true;
}

/**
 * @brief Load a separately compiled ELF into one board-owned root.
 * @param[in,out] pages Empty initialized ownership set.
 * @param[in] native Board-prepared native storage.
 * @param[in] machine Target ELF machine.
 * @param[in] alignment Entry alignment in bytes.
 * @param[in,out] caller Trusted syscall and reclamation state.
 * @param[out] image Output loaded process descriptor.
 * @return true on successful load.
 */
static bool
load(cnor_process_pages_t *pages, const cnor_process_image_t *native, uint16_t machine,
     uint32_t alignment, cnor_qemu_program_caller_t *caller, cnor_process_image_t *image)
{
    cnor_process_load_config_t config = {machine,
                                         alignment,
                                         CNOR_QEMU_PROGRAM_CODE,
                                         CNOR_QEMU_PROGRAM_USER_END,
                                         CNOR_QEMU_PROGRAM_STACK,
                                         CNOR_QEMU_PROGRAM_PAGE,
                                         native->native,
                                         native->continuation,
                                         caller};
    return cnor_process_load_elf32(
        pages, cnor_qemu_program_elf,
        (uintptr_t)cnor_qemu_program_elf_end - (uintptr_t)cnor_qemu_program_elf, &config, image);
}

/**
 * @brief Verify each saved private frame is available again in allocation order.
 * @param[in,out] physical Initialized allocator.
 * @param[in] expected Previously owned physical pages in allocation order.
 * @param[in] count Number of expected records.
 * @return true when each frame can be reacquired and released.
 */
static bool
reuse(cnor_physical_t *physical, const uint64_t *expected, size_t count)
{
    uint64_t frames[CNOR_QEMU_PROGRAM_PAGES * CNOR_QEMU_PROGRAM_PHASE_TWO];
    size_t allocated = 0;
    bool ok = true;
    while (allocated < count && cnor_physical_allocate(physical, &frames[allocated]))
    {
        ok = frames[allocated] == expected[allocated] && ok;
        ++allocated;
    }
    ok = allocated == count && ok;
    while (allocated)
    {
        ok = cnor_physical_release(physical, frames[--allocated]) && ok;
    }
    return ok;
}

bool
cnor_qemu_program_probe(cnor_physical_t *physical, const cnor_process_image_t *first,
                        const cnor_process_image_t *second, cnor_space_select_fn_t select,
                        cnor_process_enter_fn_t enter, uint16_t machine, uint32_t alignment)
{
    cnor_process_page_t storage_a[CNOR_QEMU_PROGRAM_PAGES], storage_b[CNOR_QEMU_PROGRAM_PAGES];
    cnor_process_pages_t a, b;
    cnor_qemu_program_shared_t shared = {0, 0};
    cnor_qemu_program_caller_t caller_a = {CNOR_QEMU_PROGRAM_PRIMARY, &shared, &a, false};
    cnor_qemu_program_caller_t caller_b = {CNOR_QEMU_PROGRAM_SECONDARY, &shared, &b, false};
    cnor_process_image_t image_a, image_b;
    cnor_space_t cpu;
    cnor_syscall_t calls;
    const cnor_syscall_entry_t entries[] = {{CNOR_QEMU_PROGRAM_ROLE, call},
                                            {CNOR_QEMU_PROGRAM_PHASE, call},
                                            {CNOR_QEMU_PROGRAM_PEER, call},
                                            {CNOR_QEMU_PROGRAM_EXIT, call}};
    if (!first || !second || first->native == second->native ||
        !cnor_process_pages_init(&a, physical, first->space, storage_a, CNOR_QEMU_PROGRAM_PAGES,
                                 fill, NULL) ||
        !cnor_process_pages_init(&b, physical, second->space, storage_b, CNOR_QEMU_PROGRAM_PAGES,
                                 fill, NULL) ||
        !cnor_space_init(&cpu, select) ||
        !cnor_syscall_init(&calls, entries, sizeof(entries) / sizeof(entries[0])))
    {
        return false;
    }
    if (!load(&a, first, machine, alignment, &caller_a, &image_a) ||
        !load(&b, second, machine, alignment, &caller_b, &image_b))
    {
        (void)cnor_process_pages_release(&a);
        (void)cnor_process_pages_release(&b);
        return false;
    }
    uint64_t expected[CNOR_QEMU_PROGRAM_PAGES * CNOR_QEMU_PROGRAM_PHASE_TWO];
    size_t count = 0;
    for (size_t i = 0; i < a.count; ++i)
    {
        expected[count++] = a.slots[i].physical;
    }
    for (size_t i = 0; i < b.count; ++i)
    {
        expected[count++] = b.slots[i].physical;
    }

    cnor_process_instance_t process_a, process_b;
    cnor_process_instance_config_t config_a = {&cpu,    &calls,   enter, CNOR_QEMU_PROGRAM_QUANTUM,
                                               reclaim, &caller_a};
    cnor_process_instance_config_t config_b = {&cpu,    &calls,   enter, CNOR_QEMU_PROGRAM_QUANTUM,
                                               reclaim, &caller_b};
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[CNOR_QEMU_PROGRAM_PHASE_TWO];
    if (!cnor_process_instance_init(&process_a, &a, &image_a, &config_a) ||
        !cnor_process_instance_init(&process_b, &b, &image_b, &config_b) ||
        !cnor_scheduler_init(&scheduler, slots, CNOR_QEMU_PROGRAM_PHASE_TWO) ||
        !cnor_scheduler_add(&scheduler, cnor_process_instance_resume, &process_a) ||
        !cnor_scheduler_add(&scheduler, cnor_process_instance_resume, &process_b))
    {
        (void)cnor_process_pages_release(&a);
        (void)cnor_process_pages_release(&b);
        return false;
    }
    cnor_scheduler_result_t result = CNOR_SCHEDULER_PROGRESS;
    for (size_t i = 0; i < CNOR_QEMU_PROGRAM_STEPS && result == CNOR_SCHEDULER_PROGRESS; ++i)
    {
        result = cnor_scheduler_step(&scheduler);
    }
    const cnor_process_session_t *session_a = cnor_process_instance_session(&process_a);
    const cnor_process_session_t *session_b = cnor_process_instance_session(&process_b);
    return result == CNOR_SCHEDULER_IDLE && !cpu.active && caller_a.returned && caller_b.returned &&
           process_a.reaped && process_b.reaped && process_a.execution.preemptive.preemptions &&
           process_b.execution.preemptive.preemptions &&
           session_a->outcome == CNOR_PROCESS_EXITED &&
           session_a->exit_code == CNOR_QEMU_PROGRAM_SUCCESS &&
           session_b->outcome == CNOR_PROCESS_FAULTED &&
           session_b->fault_reason == CNOR_EXCEPTION_PROTECTION &&
           session_b->fault_address == CNOR_QEMU_PROGRAM_CODE && !a.count && !b.count &&
           reuse(physical, expected, count);
}
