/**
 * @file
 * @brief Bounded copy/seal/release state machine with explicit protection strength.
 */
#include "cnor/module/arena.h"
#include "lh/memory/bytes.h"
#include "lh/memory/view.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/address/limits.h"
#include "lh/types/boolean.h"

/**
 * @brief Clear the complete writable region and synchronize the native backend.
 * @param[in,out] arena Initialized writable arena.
 */
static void
clear(cnor_module_arena_t *arena)
{
    volatile lh_uint8_t *bytes = arena->bytes;
    for (lh_size_t i = 0; i < arena->capacity; ++i)
    {
        bytes[i] = 0;
    }
    arena->backend->sync(arena->backend->context);
}

lh_bool_t
cnor_module_arena_init(cnor_module_arena_t *arena, lh_uint8_t *bytes, lh_size_t capacity,
                       const cnor_module_arena_backend_t *backend,
                       cnor_module_code_policy_t minimum)
{
    if (!arena || arena->sealed || !bytes || !capacity ||
        capacity > LH_UINTPTR_MAX - (lh_uintptr_t)bytes || !backend || !backend->protect ||
        !backend->sync || (unsigned)minimum > CNOR_MODULE_CODE_WX || backend->policy < minimum ||
        (unsigned)backend->policy > CNOR_MODULE_CODE_WX ||
        !backend->protect(backend->context, LH_FALSE))
    {
        return LH_FALSE;
    }
    arena->bytes = bytes;
    arena->capacity = capacity;
    arena->backend = backend;
    arena->sealed = LH_FALSE;
    clear(arena);
    return LH_TRUE;
}

lh_bool_t
cnor_module_arena_stage(cnor_module_arena_t *arena, const lh_uint8_t *bytes, lh_size_t size)
{
    if (!arena || !arena->backend || arena->sealed || !bytes || !size || size > arena->capacity ||
        size > LH_UINTPTR_MAX - (lh_uintptr_t)bytes ||
        ((lh_uintptr_t)bytes < (lh_uintptr_t)arena->bytes + arena->capacity &&
         (lh_uintptr_t)arena->bytes < (lh_uintptr_t)bytes + size))
    {
        return LH_FALSE;
    }
    lh_uint8_t *padding =
        lh_memory_view_write(arena->bytes, arena->capacity, size, arena->capacity - size);
    if (!padding)
    {
        return LH_FALSE;
    }
    lh_memory_bytes_copy(arena->bytes, bytes, size);
    lh_memory_bytes_fill(padding, 0, arena->capacity - size);
    arena->backend->sync(arena->backend->context);
    if (!arena->backend->protect(arena->backend->context, LH_TRUE))
    {
        clear(arena);
        return LH_FALSE;
    }
    arena->sealed = LH_TRUE;
    return LH_TRUE;
}

lh_bool_t
cnor_module_arena_release(cnor_module_arena_t *arena)
{
    if (!arena || !arena->backend || !arena->sealed ||
        !arena->backend->protect(arena->backend->context, LH_FALSE))
    {
        return LH_FALSE;
    }
    arena->sealed = LH_FALSE;
    clear(arena);
    return LH_TRUE;
}
