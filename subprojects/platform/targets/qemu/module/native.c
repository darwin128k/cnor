/**
 * @file
 * @brief Bare-metal code arena permission changes and controlled hardware fault proof.
 */
#include "targets/qemu/module/native.h"
#include "cnor/elf32/layout.h"
#include "cnor/module/image/format.h"
#if defined(CNOR_QEMU_MODULE_ARM)
#    include "adapters/hardware/arm/paging/paging.h"
#    include "adapters/hardware/arm/exception/exception.h"
#else
#    include "adapters/hardware/x86/paging/paging.h"
#    include "adapters/hardware/x86/exception/exception.h"
#endif

/**
 * @brief Native MMU control bit.
 */
#ifndef CNOR_QEMU_MODULE_MMU
#    if defined(CNOR_QEMU_MODULE_ARM)
#        define CNOR_QEMU_MODULE_MMU 1u
#    else
#        define CNOR_QEMU_MODULE_MMU 0x80000000u
#    endif
#endif
/**
 * @brief ARM instruction/data caches must be disabled in this profile.
 */
#ifndef CNOR_QEMU_MODULE_ARM_CACHE
#    define CNOR_QEMU_MODULE_ARM_CACHE 0x1004u
#endif
/**
 * @brief CR0 write-protect bit for supervisor accesses on x86.
 */
#ifndef CNOR_QEMU_MODULE_X86_WRITE_PROTECT
#    define CNOR_QEMU_MODULE_X86_WRITE_PROTECT 0x10000u
#endif
/**
 * @brief Required native callback alignment in bytes.
 */
#ifndef CNOR_QEMU_MODULE_ALIGNMENT
#    if defined(CNOR_QEMU_MODULE_ARM)
#        define CNOR_QEMU_MODULE_ALIGNMENT 4u
#    else
#        define CNOR_QEMU_MODULE_ALIGNMENT 1u
#    endif
#endif
/**
 * @brief Native ELF machine corresponding to the selected backend.
 */
#ifndef CNOR_QEMU_MODULE_MACHINE
#    if defined(CNOR_QEMU_MODULE_ARM)
#        define CNOR_QEMU_MODULE_MACHINE CNOR_ELF32_MACHINE_ARM
#    else
#        define CNOR_QEMU_MODULE_MACHINE CNOR_ELF32_MACHINE_X86
#    endif
#endif

/**
 * @brief Aligned dedicated native code arena.
 */
extern uint8_t cnor_qemu_module_arena[];
/**
 * @brief Exclusive end of native code arena.
 */
extern uint8_t cnor_qemu_module_arena_end[];
/**
 * @brief Exact controlled store instruction.
 */
extern uint8_t cnor_qemu_module_write_instruction[];
/**
 * @brief Exact continuation after the rejected store.
 */
extern uint8_t cnor_qemu_module_write_continuation[];

/**
 * @brief Read native execution-mode control register.
 * @return Native control register value.
 */
extern uint32_t
cnor_qemu_module_control(void);

/**
 * @brief Synchronize executable bytes according to the native architecture.
 */
extern void
cnor_qemu_module_sync(void);

/**
 * @brief Attempt a single byte store through the current mapping.
 * @param[in,out] address Exact test address.
 * @param[in] value Deliberately different byte.
 */
extern void
cnor_qemu_module_try_write(uint8_t *address, uint32_t value);

/**
 * @brief Confirm that the current hardware mode matches the chosen arena policy.
 * @param[in] space Active address space or null for flat mode.
 * @return true when the native controls enforce the selected profile.
 */
static bool
mode_valid(const cnor_virtual_t *space)
{
    uint32_t control = cnor_qemu_module_control();
#if defined(CNOR_QEMU_MODULE_ARM)
    if (control & CNOR_QEMU_MODULE_ARM_CACHE)
    {
        return false;
    }
#else
    if (space && !(control & CNOR_QEMU_MODULE_X86_WRITE_PROTECT))
    {
        return false;
    }
#endif
    return ((control & CNOR_QEMU_MODULE_MMU) != 0) == (space != NULL);
}

/**
 * @brief Change permissions of the single exclusive identity page in place.
 * @param[in,out] context Native arena state.
 * @param[in] sealed True for supervisor read-only executable mode.
 * @return true after a verified transition.
 */
static bool
protect(void *context, bool sealed)
{
    cnor_qemu_module_native_t *native = context;
    if (!mode_valid(native->space))
    {
        return false;
    }
    if (!native->space)
    {
        return true;
    }
    uintptr_t base = (uintptr_t)cnor_qemu_module_arena;
#if defined(CNOR_QEMU_MODULE_ARM)
    return cnor_arm_paging_protect_identity(native->space->backend->context, base, !sealed);
#else
    return cnor_x86_paging_protect_identity(native->space->backend->context, base, !sealed);
#endif
}

/**
 * @brief Synchronize the native instruction path after arena data changes.
 * @param[in,out] context Borrowed native state.
 */
static void
sync(void *context)
{
    (void)context;
    cnor_qemu_module_sync();
}

/**
 * @brief Record only the expected supervisor protection abort.
 * @param[in,out] context Native proof state.
 * @param[in] event Normalized synchronous exception.
 * @return RESUME to the explicitly armed continuation, otherwise STOP.
 */
static cnor_exception_action_t
rejected_write(void *context, const cnor_exception_event_t *event)
{
    cnor_qemu_module_native_t *native = context;
    if (native->fault_seen || event->user_mode || event->kind != CNOR_EXCEPTION_PAGE_FAULT ||
        event->reason != CNOR_EXCEPTION_PROTECTION ||
        event->address != (uintptr_t)cnor_qemu_module_arena ||
        event->instruction != (uintptr_t)cnor_qemu_module_write_instruction ||
#if defined(CNOR_QEMU_MODULE_ARM)
        event->access != CNOR_EXCEPTION_ACCESS_UNKNOWN)
#else
        event->access != CNOR_EXCEPTION_ACCESS_WRITE)
#endif
    {
        return CNOR_EXCEPTION_STOP;
    }
    native->fault_seen = true;
    return CNOR_EXCEPTION_RESUME;
}

/**
 * @brief Prove a sealed instruction byte cannot be modified by a supervisor store.
 * No writable mapping is installed by the fault policy; it resumes at a known label.
 * @param[in,out] native Native sealed arena.
 * @return true after a real abort and verified unchanged read-only translation.
 */
static bool
prove_read_only(cnor_qemu_module_native_t *native)
{
    cnor_exception_dispatcher_t dispatcher;
    cnor_virtual_mapping_t mapping;
    uintptr_t address = (uintptr_t)cnor_qemu_module_arena;
    native->fault_seen = false;
    if (!cnor_virtual_lookup(native->space, address, &mapping) || mapping.physical != address ||
        mapping.user || mapping.writable ||
        !cnor_exception_init(&dispatcher, rejected_write, native) ||
        !cnor_exception_arm_recovery(&dispatcher, address,
                                     (uintptr_t)cnor_qemu_module_write_instruction,
                                     (uintptr_t)cnor_qemu_module_write_continuation))
    {
        return false;
    }
#if defined(CNOR_QEMU_MODULE_ARM)
    if (!cnor_arm_exception_attach(&dispatcher))
#else
    if (!cnor_x86_exception_attach(&dispatcher))
#endif
    {
        return false;
    }
    volatile uint8_t *byte = cnor_qemu_module_arena;
    uint8_t original = *byte;
    cnor_qemu_module_try_write(cnor_qemu_module_arena, original ^ UINT8_MAX);
#if defined(CNOR_QEMU_MODULE_ARM)
    cnor_arm_exception_detach();
#else
    cnor_x86_exception_detach();
#endif
    return native->fault_seen && !dispatcher.recovery.armed && *byte == original &&
           cnor_virtual_lookup(native->space, address, &mapping) && mapping.physical == address &&
           !mapping.writable && !mapping.user;
}

/**
 * @brief Stop the smoke guest on an unrecoverable sealed-arena violation.
 * The emulator timeout reports failure rather than disabling protection on live code.
 */
static void
stop_smoke(void)
{
    for (;;)
    {
    }
}

/**
 * @brief Stage code and produce callbacks only after the arena is sealed.
 * @param[in,out] context Native arena ownership state.
 * @param[in] view Validated image and callback offsets.
 * @param[out] start Required start callback.
 * @param[out] stop Optional stop callback.
 * @return true after successful copy, seal and native protection proof.
 */
static bool
stage(void *context, const cnor_module_image_view_t *view, cnor_module_start_fn_t *start,
      cnor_module_stop_fn_t *stop)
{
    cnor_qemu_module_native_t *native = context;
    if (!native || !cnor_module_arena_stage(&native->arena, view->payload, view->payload_size))
    {
        return false;
    }
    if (native->space && !prove_read_only(native))
    {
        if (!cnor_module_arena_release(&native->arena))
        {
            stop_smoke();
        }
        return false;
    }
    *start = (cnor_module_start_fn_t)((uintptr_t)cnor_qemu_module_arena + view->start);
    *stop = view->stop == CNOR_MODULE_IMAGE_NO_STOP
                ? NULL
                : (cnor_module_stop_fn_t)((uintptr_t)cnor_qemu_module_arena + view->stop);
    return true;
}

/**
 * @brief Revoke sealed mode and clear code after references have drained.
 * @param[in,out] context Native arena ownership state.
 * @return true after release, false preserving sealed ownership.
 */
static bool
release(void *context)
{
    cnor_qemu_module_native_t *native = context;
    return native && cnor_module_arena_release(&native->arena);
}

bool
cnor_qemu_module_backend(cnor_module_image_backend_t *backend, cnor_qemu_module_native_t *native,
                         cnor_virtual_t *space, cnor_module_code_policy_t minimum)
{
    size_t capacity = (uintptr_t)cnor_qemu_module_arena_end - (uintptr_t)cnor_qemu_module_arena;
    if (!backend || !native || native->arena.sealed || !mode_valid(space) ||
        (space && (cnor_virtual_page_size(space) != capacity ||
                   ((uintptr_t)cnor_qemu_module_arena & (capacity - 1u)))))
    {
        return false;
    }
    native->space = space;
    native->fault_seen = false;
    native->memory.policy = space ? CNOR_MODULE_CODE_READ_ONLY : CNOR_MODULE_CODE_FLAT;
    native->memory.protect = protect;
    native->memory.sync = sync;
    native->memory.context = native;
    if (!cnor_module_arena_init(&native->arena, cnor_qemu_module_arena, capacity, &native->memory,
                                minimum))
    {
        return false;
    }
    backend->machine = CNOR_QEMU_MODULE_MACHINE;
    backend->alignment = CNOR_QEMU_MODULE_ALIGNMENT;
    backend->stage = stage;
    backend->release = release;
    backend->context = native;
    return true;
}

bool
cnor_qemu_module_cleared(void)
{
    size_t capacity = (uintptr_t)cnor_qemu_module_arena_end - (uintptr_t)cnor_qemu_module_arena;
    for (size_t i = 0; i < capacity; ++i)
    {
        if (cnor_qemu_module_arena[i])
        {
            return false;
        }
    }
    return true;
}

bool
cnor_qemu_module_finish(const cnor_qemu_module_native_t *native)
{
    if (!native)
    {
        return false;
    }
    if (native->arena.sealed)
    {
        stop_smoke();
    }
    return (!native->space || native->fault_seen) && cnor_qemu_module_cleared();
}
