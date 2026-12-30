/**
 * @file
 * @brief Bounded copy/seal/release state machine with explicit protection strength.
 */
#include "cnor/module/arena.h"
#include "cnor/memory/bytes.h"
#include "cnor/memory/view.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Clear the complete writable region and synchronize the native backend.
 * @param[in,out] arena Initialized writable arena.
 */
static void
clear(cnor_module_arena_t *arena)
{
    volatile cnor_uint8_t *bytes = arena->bytes;
    for (cnor_size_t i = 0; i < arena->capacity; ++i)
    {
        bytes[i] = 0;
    }
    arena->backend->sync(arena->backend->context);
}

cnor_bool_t
cnor_module_arena_init(cnor_module_arena_t *arena, cnor_uint8_t *bytes, cnor_size_t capacity,
                       const cnor_module_arena_backend_t *backend,
                       cnor_module_code_policy_t minimum)
{
    if (!arena || arena->sealed || !bytes || !capacity ||
        capacity > CNOR_UINTPTR_MAX - (cnor_uintptr_t)bytes || !backend || !backend->protect ||
        !backend->sync || (unsigned)minimum > CNOR_MODULE_CODE_WX || backend->policy < minimum ||
        (unsigned)backend->policy > CNOR_MODULE_CODE_WX ||
        !backend->protect(backend->context, CNOR_FALSE))
    {
        return CNOR_FALSE;
    }
    arena->bytes = bytes;
    arena->capacity = capacity;
    arena->backend = backend;
    arena->sealed = CNOR_FALSE;
    clear(arena);
    return CNOR_TRUE;
}

cnor_bool_t
cnor_module_arena_stage(cnor_module_arena_t *arena, const cnor_uint8_t *bytes, cnor_size_t size)
{
    if (!arena || !arena->backend || arena->sealed || !bytes || !size || size > arena->capacity ||
        size > CNOR_UINTPTR_MAX - (cnor_uintptr_t)bytes ||
        ((cnor_uintptr_t)bytes < (cnor_uintptr_t)arena->bytes + arena->capacity &&
         (cnor_uintptr_t)arena->bytes < (cnor_uintptr_t)bytes + size))
    {
        return CNOR_FALSE;
    }
    cnor_uint8_t *padding =
        cnor_memory_view_write(arena->bytes, arena->capacity, size, arena->capacity - size);
    if (!padding)
    {
        return CNOR_FALSE;
    }
    cnor_memory_bytes_copy(arena->bytes, bytes, size);
    cnor_memory_bytes_fill(padding, 0, arena->capacity - size);
    arena->backend->sync(arena->backend->context);
    if (!arena->backend->protect(arena->backend->context, CNOR_TRUE))
    {
        clear(arena);
        return CNOR_FALSE;
    }
    arena->sealed = CNOR_TRUE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_module_arena_release(cnor_module_arena_t *arena)
{
    if (!arena || !arena->backend || !arena->sealed ||
        !arena->backend->protect(arena->backend->context, CNOR_FALSE))
    {
        return CNOR_FALSE;
    }
    arena->sealed = CNOR_FALSE;
    clear(arena);
    return CNOR_TRUE;
}
