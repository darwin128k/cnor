/**
 * @file
 * @brief Bare-metal code arena permission changes and controlled hardware fault proof.
 */
#include "targets/qemu/module/native.h"
#include "cnor/elf32/layout.h"
#include "cnor/module/image/format.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"
#if defined(CNOR_QEMU_MODULE_ARM)
#    include "adapters/hardware/arm/paging/paging.h"
#    include "adapters/hardware/arm/exception/exception.h"
#else
#    include "adapters/hardware/x86/paging/paging.h"
#    include "adapters/hardware/x86/exception/exception.h"

#endif /* defined(CNOR_QEMU_MODULE_ARM) */

/**
 * @brief Native MMU control bit.
 */
#ifndef CNOR_QEMU_MODULE_MMU
#    if defined(CNOR_QEMU_MODULE_ARM)
#        define CNOR_QEMU_MODULE_MMU 1u
#    else
#        define CNOR_QEMU_MODULE_MMU 0x80000000u

#    endif /* defined(CNOR_QEMU_MODULE_ARM) */

#endif /* CNOR_QEMU_MODULE_MMU */
/**
 * @brief ARM instruction/data caches must be disabled in this profile.
 */
#ifndef CNOR_QEMU_MODULE_ARM_CACHE
#    define CNOR_QEMU_MODULE_ARM_CACHE 0x1004u

#endif /* CNOR_QEMU_MODULE_ARM_CACHE */
/**
 * @brief CR0 write-protect bit for supervisor accesses on x86.
 */
#ifndef CNOR_QEMU_MODULE_X86_WRITE_PROTECT
#    define CNOR_QEMU_MODULE_X86_WRITE_PROTECT 0x10000u

#endif /* CNOR_QEMU_MODULE_X86_WRITE_PROTECT */
/**
 * @brief Required native callback alignment in bytes.
 */
#ifndef CNOR_QEMU_MODULE_ALIGNMENT
#    if defined(CNOR_QEMU_MODULE_ARM)
#        define CNOR_QEMU_MODULE_ALIGNMENT 4u
#    else
#        define CNOR_QEMU_MODULE_ALIGNMENT 1u

#    endif /* defined(CNOR_QEMU_MODULE_ARM) */

#endif /* CNOR_QEMU_MODULE_ALIGNMENT */
/**
 * @brief Native ELF machine corresponding to the selected backend.
 */
#ifndef CNOR_QEMU_MODULE_MACHINE
#    if defined(CNOR_QEMU_MODULE_ARM)
#        define CNOR_QEMU_MODULE_MACHINE CNOR_ELF32_MACHINE_ARM
#    else
#        define CNOR_QEMU_MODULE_MACHINE CNOR_ELF32_MACHINE_X86

#    endif /* defined(CNOR_QEMU_MODULE_ARM) */

#endif /* CNOR_QEMU_MODULE_MACHINE */

/**
 * @brief Aligned dedicated native code arena.
 */
extern cnor_uint8_t cnor_qemu_module_arena[];
/**
 * @brief Exclusive end of native code arena.
 */
extern cnor_uint8_t cnor_qemu_module_arena_end[];
/**
 * @brief Exact controlled store instruction.
 */
extern cnor_uint8_t cnor_qemu_module_write_instruction[];
/**
 * @brief Exact continuation after the rejected store.
 */
extern cnor_uint8_t cnor_qemu_module_write_continuation[];

/**
 * @brief Read native execution-mode control register.
 * @return Native control register value.
 */
extern cnor_uint32_t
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
cnor_qemu_module_try_write(cnor_uint8_t *address, cnor_uint32_t value);

/**
 * @brief Confirm that the current hardware mode matches the chosen arena policy.
 * @param[in] space Active address space or null for flat mode.
 * @return true when the native controls enforce the selected profile.
 */
static cnor_bool_t
mode_valid(const cnor_virtual_t *space)
{
    cnor_uint32_t control = cnor_qemu_module_control();
#if defined(CNOR_QEMU_MODULE_ARM)
    if (control & CNOR_QEMU_MODULE_ARM_CACHE)
    {
        return CNOR_FALSE;
    }
#else
    if (space && !(control & CNOR_QEMU_MODULE_X86_WRITE_PROTECT))
    {
        return CNOR_FALSE;
    }

#endif /* defined(CNOR_QEMU_MODULE_ARM) */
    return ((control & CNOR_QEMU_MODULE_MMU) != 0) == (space != CNOR_NULL);
}

/**
 * @brief Change permissions of one independently reserved identity page in place.
 * @param[in,out] context Native arena state.
 * @param[in] sealed True for supervisor read-only executable mode.
 * @return true after a verified transition.
 */
static cnor_bool_t
protect(void *context, cnor_bool_t sealed)
{
    cnor_qemu_module_page_t *page = context;
    if (!mode_valid(page->space))
    {
        return CNOR_FALSE;
    }
    if (!page->space)
    {
        return CNOR_TRUE;
    }
    cnor_uintptr_t base = page->base;
#if defined(CNOR_QEMU_MODULE_ARM)
    return cnor_arm_paging_protect_identity(page->space->backend->context, base, !sealed);
#else
    return cnor_x86_paging_protect_identity(page->space->backend->context, base, !sealed);

#endif /* defined(CNOR_QEMU_MODULE_ARM) */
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
        event->address != (cnor_uintptr_t)cnor_module_arena_pool_address(&native->lease) ||
        event->instruction != (cnor_uintptr_t)cnor_qemu_module_write_instruction ||
#if defined(CNOR_QEMU_MODULE_ARM)
        event->access != CNOR_EXCEPTION_ACCESS_UNKNOWN)
#else
        event->access != CNOR_EXCEPTION_ACCESS_WRITE)

#endif /* defined(CNOR_QEMU_MODULE_ARM) */
    {
        return CNOR_EXCEPTION_STOP;
    }
    native->fault_seen = CNOR_TRUE;
    return CNOR_EXCEPTION_RESUME;
}

/**
 * @brief Prove a sealed instruction byte cannot be modified by a supervisor store.
 * No writable mapping is installed by the fault policy; it resumes at a known label.
 * @param[in,out] native Native sealed arena.
 * @return true after a real abort and verified unchanged read-only translation.
 */
static cnor_bool_t
prove_read_only(cnor_qemu_module_native_t *native)
{
    cnor_exception_dispatcher_t dispatcher;
    cnor_virtual_mapping_t mapping;
    cnor_uintptr_t address = (cnor_uintptr_t)cnor_module_arena_pool_address(&native->lease);
    if (!address)
    {
        return CNOR_FALSE;
    }
    native->fault_seen = CNOR_FALSE;
    if (!cnor_virtual_lookup(native->pool->space, address, &mapping) ||
        mapping.physical != address || mapping.user || mapping.writable ||
        !cnor_exception_init(&dispatcher, rejected_write, native) ||
        !cnor_exception_arm_recovery(&dispatcher, address,
                                     (cnor_uintptr_t)cnor_qemu_module_write_instruction,
                                     (cnor_uintptr_t)cnor_qemu_module_write_continuation))
    {
        return CNOR_FALSE;
    }
#if defined(CNOR_QEMU_MODULE_ARM)
    if (!cnor_arm_exception_attach(&dispatcher))
#else
    if (!cnor_x86_exception_attach(&dispatcher))

#endif /* defined(CNOR_QEMU_MODULE_ARM) */
    {
        return CNOR_FALSE;
    }
    volatile cnor_uint8_t *byte = (volatile cnor_uint8_t *)address;
    cnor_uint8_t original = *byte;
    cnor_qemu_module_try_write((cnor_uint8_t *)address, original ^ CNOR_UINT8_MAX);
#if defined(CNOR_QEMU_MODULE_ARM)
    cnor_arm_exception_detach();
#else
    cnor_x86_exception_detach();

#endif /* defined(CNOR_QEMU_MODULE_ARM) */
    return native->fault_seen && !dispatcher.recovery.armed && *byte == original &&
           cnor_virtual_lookup(native->pool->space, address, &mapping) &&
           mapping.physical == address && !mapping.writable && !mapping.user;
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
static cnor_bool_t
stage(void *context, const cnor_module_image_view_t *view, cnor_module_start_fn_t *start,
      cnor_module_stop_fn_t *stop)
{
    cnor_qemu_module_native_t *native = context;
    if (!native || !cnor_module_arena_pool_acquire(&native->pool->pool, &native->lease,
                                                   view->payload_size, native->minimum))
    {
        return CNOR_FALSE;
    }
    native->fault_seen = CNOR_FALSE;
    if (!cnor_module_arena_pool_stage(&native->lease, view->payload, view->payload_size) ||
        (native->pool->space && !prove_read_only(native)))
    {
        if (!cnor_module_arena_pool_release(&native->lease))
        {
            stop_smoke();
        }
        return CNOR_FALSE;
    }
    cnor_uintptr_t address = (cnor_uintptr_t)cnor_module_arena_pool_address(&native->lease);
    *start = (cnor_module_start_fn_t)(address + view->start);
    *stop = view->stop == CNOR_MODULE_IMAGE_NO_STOP ? CNOR_NULL
                                                    : (cnor_module_stop_fn_t)(address + view->stop);
    return CNOR_TRUE;
}

/**
 * @brief Revoke sealed mode and clear code after references have drained.
 * @param[in,out] context Native arena ownership state.
 * @return true after release, false preserving sealed ownership.
 */
static cnor_bool_t
release(void *context)
{
    cnor_qemu_module_native_t *native = context;
    return native && cnor_module_arena_pool_release(&native->lease);
}

cnor_bool_t
cnor_qemu_module_pool_init(cnor_qemu_module_pool_t *pool, cnor_virtual_t *space)
{
    cnor_size_t capacity =
        (cnor_uintptr_t)cnor_qemu_module_arena_end - (cnor_uintptr_t)cnor_qemu_module_arena;
    if (!pool || pool->pool.self || !mode_valid(space) ||
        capacity != CNOR_QEMU_MODULE_PAGE_BYTES * CNOR_QEMU_MODULE_PAGE_COUNT ||
        (space && (cnor_virtual_page_size(space) != CNOR_QEMU_MODULE_PAGE_BYTES ||
                   ((cnor_uintptr_t)cnor_qemu_module_arena & (CNOR_QEMU_MODULE_PAGE_BYTES - 1u)))))
    {
        return CNOR_FALSE;
    }
    pool->space = space;
    for (cnor_size_t i = 0; i < CNOR_QEMU_MODULE_PAGE_COUNT; ++i)
    {
        cnor_uint8_t *base = cnor_qemu_module_arena + i * CNOR_QEMU_MODULE_PAGE_BYTES;
        pool->pages[i].space = space;
        pool->pages[i].base = (cnor_uintptr_t)base;
        pool->memory[i].policy = space ? CNOR_MODULE_CODE_READ_ONLY : CNOR_MODULE_CODE_FLAT;
        pool->memory[i].protect = protect;
        pool->memory[i].sync = sync;
        pool->memory[i].context = &pool->pages[i];
        pool->slots[i].bytes = base;
        pool->slots[i].capacity = CNOR_QEMU_MODULE_PAGE_BYTES;
        pool->slots[i].backend = &pool->memory[i];
        pool->slots[i].arena.sealed = CNOR_FALSE;
        pool->slots[i].owner = CNOR_NULL;
    }
    return cnor_module_arena_pool_init(&pool->pool, pool->slots, CNOR_QEMU_MODULE_PAGE_COUNT);
}

cnor_bool_t
cnor_qemu_module_backend(cnor_module_image_backend_t *backend, cnor_qemu_module_native_t *native,
                         cnor_qemu_module_pool_t *pool, cnor_module_code_policy_t minimum)
{
    if (!backend || !native || native->lease.pool || !pool || pool->pool.self != &pool->pool ||
        !mode_valid(pool->space) ||
        (unsigned)minimum > (pool->space ? CNOR_MODULE_CODE_READ_ONLY : CNOR_MODULE_CODE_FLAT))
    {
        return CNOR_FALSE;
    }
    native->pool = pool;
    native->minimum = minimum;
    native->fault_seen = CNOR_FALSE;
    backend->machine = CNOR_QEMU_MODULE_MACHINE;
    backend->alignment = CNOR_QEMU_MODULE_ALIGNMENT;
    backend->stage = stage;
    backend->release = release;
    backend->context = native;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_qemu_module_contains(const cnor_qemu_module_native_t *native, cnor_uintptr_t address)
{
    cnor_uintptr_t base =
        native ? (cnor_uintptr_t)cnor_module_arena_pool_address(&native->lease) : 0;
    if (!base || address < base || address - base >= CNOR_QEMU_MODULE_PAGE_BYTES)
    {
        return CNOR_FALSE;
    }
    cnor_virtual_mapping_t mapping;
    return !native->pool->space || (cnor_virtual_lookup(native->pool->space, base, &mapping) &&
                                    mapping.physical == base && !mapping.writable && !mapping.user);
}

cnor_bool_t
cnor_qemu_module_finish(const cnor_qemu_module_pool_t *pool)
{
    if (!pool || pool->pool.self != &pool->pool)
    {
        return CNOR_FALSE;
    }
    if (cnor_module_arena_pool_used(&pool->pool))
    {
        stop_smoke();
    }
    cnor_size_t capacity =
        (cnor_uintptr_t)cnor_qemu_module_arena_end - (cnor_uintptr_t)cnor_qemu_module_arena;
    for (cnor_size_t i = 0; i < capacity; ++i)
    {
        if (cnor_qemu_module_arena[i])
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}
