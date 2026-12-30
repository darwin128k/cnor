/**
 * @file
 * @brief Bounded copy/seal/release state machine with explicit protection strength.
 */
#include "cnor/module/arena.h"
#include "cnor/memory/bytes.h"
#include "cnor/memory/view.h"

/**
 * @brief Clear the complete writable region and synchronize the native backend.
 * @param[in,out] arena Initialized writable arena.
 */
static void
clear(cnor_module_arena_t *arena)
{
    volatile uint8_t *bytes = arena->bytes;
    for (size_t i = 0; i < arena->capacity; ++i)
    {
        bytes[i] = 0;
    }
    arena->backend->sync(arena->backend->context);
}

bool
cnor_module_arena_init(cnor_module_arena_t *arena, uint8_t *bytes, size_t capacity,
                       const cnor_module_arena_backend_t *backend,
                       cnor_module_code_policy_t minimum)
{
    if (!arena || arena->sealed || !bytes || !capacity ||
        capacity > UINTPTR_MAX - (uintptr_t)bytes || !backend || !backend->protect ||
        !backend->sync || (unsigned)minimum > CNOR_MODULE_CODE_WX || backend->policy < minimum ||
        (unsigned)backend->policy > CNOR_MODULE_CODE_WX ||
        !backend->protect(backend->context, false))
    {
        return false;
    }
    arena->bytes = bytes;
    arena->capacity = capacity;
    arena->backend = backend;
    arena->sealed = false;
    clear(arena);
    return true;
}

bool
cnor_module_arena_stage(cnor_module_arena_t *arena, const uint8_t *bytes, size_t size)
{
    if (!arena || !arena->backend || arena->sealed || !bytes || !size || size > arena->capacity ||
        size > UINTPTR_MAX - (uintptr_t)bytes ||
        ((uintptr_t)bytes < (uintptr_t)arena->bytes + arena->capacity &&
         (uintptr_t)arena->bytes < (uintptr_t)bytes + size))
    {
        return false;
    }
    uint8_t *padding =
        cnor_memory_view_write(arena->bytes, arena->capacity, size, arena->capacity - size);
    if (!padding)
    {
        return false;
    }
    cnor_memory_bytes_copy(arena->bytes, bytes, size);
    cnor_memory_bytes_fill(padding, 0, arena->capacity - size);
    arena->backend->sync(arena->backend->context);
    if (!arena->backend->protect(arena->backend->context, true))
    {
        clear(arena);
        return false;
    }
    arena->sealed = true;
    return true;
}

bool
cnor_module_arena_release(cnor_module_arena_t *arena)
{
    if (!arena || !arena->backend || !arena->sealed ||
        !arena->backend->protect(arena->backend->context, false))
    {
        return false;
    }
    arena->sealed = false;
    clear(arena);
    return true;
}
