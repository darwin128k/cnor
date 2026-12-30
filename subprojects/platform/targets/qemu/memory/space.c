/**
 * @file
 * @brief Verify real isolation of mappings through two native page-table roots.
 */
#include "targets/qemu/memory/space.h"
#include "targets/qemu/memory/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_qemu_space_probe(cnor_physical_t *physical, cnor_virtual_t *first_space,
                      cnor_virtual_t *second_space, void *first, void *second,
                      cnor_space_select_fn_t select)
{
    cnor_uint64_t frame_a, frame_b;
    cnor_space_t cpu;
    if (!cnor_space_init(&cpu, select) || !cnor_physical_allocate(physical, &frame_a))
    {
        return CNOR_FALSE;
    }
    if (!cnor_physical_allocate(physical, &frame_b))
    {
        (void)cnor_physical_release(physical, frame_a);
        return CNOR_FALSE;
    }
    volatile cnor_uint32_t *a = (volatile cnor_uint32_t *)(cnor_uintptr_t)frame_a;
    volatile cnor_uint32_t *b = (volatile cnor_uint32_t *)(cnor_uintptr_t)frame_b;
    volatile cnor_uint32_t *alias =
        (volatile cnor_uint32_t *)(cnor_uintptr_t)CNOR_QEMU_VIRTUAL_ALIAS;
    *a = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    *b = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    cnor_virtual_mapping_t ma, mb;
    cnor_bool_t ok =
        cnor_virtual_map_user(first_space, CNOR_QEMU_VIRTUAL_ALIAS, frame_a, CNOR_TRUE) &&
        cnor_virtual_map_user(second_space, CNOR_QEMU_VIRTUAL_ALIAS, frame_b, CNOR_TRUE) &&
        cnor_virtual_lookup(first_space, CNOR_QEMU_VIRTUAL_ALIAS, &ma) &&
        cnor_virtual_lookup(second_space, CNOR_QEMU_VIRTUAL_ALIAS, &mb) && ma.user && mb.user &&
        ma.writable && mb.writable && ma.physical == frame_a && mb.physical == frame_b &&
        cnor_space_select(&cpu, first) && *alias == CNOR_QEMU_MEMORY_PATTERN_FIRST;
    if (ok)
    {
        *alias = CNOR_QEMU_MEMORY_PATTERN_SECOND;
        ok = cnor_space_select(&cpu, second) && *alias == CNOR_QEMU_MEMORY_PATTERN_SECOND;
    }
    if (ok)
    {
        *alias = CNOR_QEMU_MEMORY_PATTERN_FIRST;
        ok = cnor_space_select(&cpu, first) && *alias == CNOR_QEMU_MEMORY_PATTERN_SECOND &&
             cnor_space_select(&cpu, second) && *alias == CNOR_QEMU_MEMORY_PATTERN_FIRST;
    }
    if (!cnor_space_select(&cpu, CNOR_NULL))
    {
        return CNOR_FALSE;
    }
    ok = ok && *a == CNOR_QEMU_MEMORY_PATTERN_SECOND && *b == CNOR_QEMU_MEMORY_PATTERN_FIRST;
    cnor_bool_t removed_a = cnor_virtual_unmap(first_space, CNOR_QEMU_VIRTUAL_ALIAS);
    cnor_bool_t removed_b = cnor_virtual_unmap(second_space, CNOR_QEMU_VIRTUAL_ALIAS);
    cnor_bool_t released_a = cnor_physical_release(physical, frame_a);
    cnor_bool_t released_b = cnor_physical_release(physical, frame_b);
    return ok && removed_a && removed_b && released_a && released_b;
}
