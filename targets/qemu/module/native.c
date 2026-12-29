/**
 * @file
 * @brief Bare-metal native callback staging into a bounded independent code arena.
 */
#include "targets/qemu/module/native.h"
#include "cnor/module/image/format.h"
#include "cnor/elf32/layout.h"

/**
 * @brief Native control-register bits that must be disabled in this smoke profile.
 */
#ifndef CNOR_QEMU_MODULE_CONTROL_MASK
#    if defined(CNOR_QEMU_MODULE_ARM)
#        define CNOR_QEMU_MODULE_CONTROL_MASK 0x5u
#    else
#        define CNOR_QEMU_MODULE_CONTROL_MASK 0x80000000u
#    endif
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
 * @brief Stage an independent module in the flat supervisor code arena.
 * @param[in,out] context Native arena ownership state.
 * @param[in] view Validated image and typed callback offsets.
 * @param[out] start Required start callback.
 * @param[out] stop Optional stop callback.
 * @return true after copying and native instruction synchronization.
 */
static bool
stage(void *context, const cnor_module_image_view_t *view, cnor_module_start_fn_t *start,
      cnor_module_stop_fn_t *stop)
{
    cnor_qemu_module_native_t *native = context;
    size_t capacity = (uintptr_t)cnor_qemu_module_arena_end - (uintptr_t)cnor_qemu_module_arena;
    if (!native || native->occupied || view->payload_size > capacity ||
        (cnor_qemu_module_control() & CNOR_QEMU_MODULE_CONTROL_MASK))
    {
        return false;
    }
    for (size_t i = 0; i < view->payload_size; ++i)
    {
        cnor_qemu_module_arena[i] = view->payload[i];
    }
    cnor_qemu_module_sync();
    *start = (cnor_module_start_fn_t)((uintptr_t)cnor_qemu_module_arena + view->start);
    *stop = view->stop == CNOR_MODULE_IMAGE_NO_STOP
                ? NULL
                : (cnor_module_stop_fn_t)((uintptr_t)cnor_qemu_module_arena + view->stop);
    native->occupied = true;
    return true;
}

/**
 * @brief Clear the entire code arena after module lifetime has ended.
 * @param[in,out] context Native arena ownership state.
 * @return true after safe clearing and instruction synchronization.
 */
static bool
release(void *context)
{
    cnor_qemu_module_native_t *native = context;
    if (!native || !native->occupied ||
        (cnor_qemu_module_control() & CNOR_QEMU_MODULE_CONTROL_MASK))
    {
        return false;
    }
    size_t capacity = (uintptr_t)cnor_qemu_module_arena_end - (uintptr_t)cnor_qemu_module_arena;
    for (size_t i = 0; i < capacity; ++i)
    {
        cnor_qemu_module_arena[i] = 0;
    }
    cnor_qemu_module_sync();
    native->occupied = false;
    return true;
}

bool
cnor_qemu_module_backend(cnor_module_image_backend_t *backend, cnor_qemu_module_native_t *native)
{
    if (!backend || !native || (cnor_qemu_module_control() & CNOR_QEMU_MODULE_CONTROL_MASK))
    {
        return false;
    }
    native->occupied = false;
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
