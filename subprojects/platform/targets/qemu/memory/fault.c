/**
 * @file
 * @brief Shared hardware translation and supervisor permission fault probe.
 */
#include "targets/qemu/memory/fault.h"
#include "targets/qemu/memory/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Exact expected order of the two synchronous events.
 */
enum cnor_qemu_exception_phase
{
    /**
     * @brief Awaiting a read of an absent virtual page.
     */
    CNOR_QEMU_EXPECT_MISSING = 0,
    /**
     * @brief Awaiting a write to the newly read-only virtual page.
     */
    CNOR_QEMU_EXPECT_PROTECTION,
    /**
     * @brief Both events were handled.
     */
    CNOR_QEMU_EXCEPTION_DONE
};
/**
 * @brief Alias for the expected event order.
 */
typedef enum cnor_qemu_exception_phase cnor_qemu_exception_phase_t;

/**
 * @brief Borrowed context of the controlled fault policy.
 */
struct cnor_qemu_exception
{
    /**
     * @brief Active virtual space.
     */
    cnor_virtual_t *space;
    /**
     * @brief Physical frame to map on the expected alias.
     */
    cnor_uint64_t frame;
    /**
     * @brief Expected virtual base of the faulting access.
     */
    cnor_uint64_t alias;
    /**
     * @brief Reported access classification for the missing read.
     */
    cnor_exception_access_t read_access;
    /**
     * @brief Reported access classification for the protected write.
     */
    cnor_exception_access_t write_access;
    /**
     * @brief Next expected event, changed synchronously by the native exception entry.
     */
    volatile cnor_qemu_exception_phase_t phase;
};
/**
 * @brief Alias for the controlled policy state.
 */
typedef struct cnor_qemu_exception cnor_qemu_exception_t;

/**
 * @brief Resolve only the expected demonstration exceptions.
 * @param[in,out] context Controlled fault-policy state.
 * @param[in] event Current normalized synchronous exception.
 * @return RESUME after a verified mapping repair, otherwise STOP.
 */
static cnor_exception_action_t
resolve(void *context, const cnor_exception_event_t *event)
{
    cnor_qemu_exception_t *state = context;
    cnor_uint64_t alias = state->alias;
    if (event->user_mode || !event->instruction)
    {
        return CNOR_EXCEPTION_STOP;
    }
    if (event->kind != CNOR_EXCEPTION_PAGE_FAULT ||
        event->address != alias + CNOR_QEMU_VIRTUAL_OFFSET)
    {
        return CNOR_EXCEPTION_STOP;
    }
    if (state->phase == CNOR_QEMU_EXPECT_MISSING && event->reason == CNOR_EXCEPTION_NOT_PRESENT &&
        event->access == state->read_access &&
        cnor_virtual_map(state->space, alias, state->frame, CNOR_FALSE))
    {
        state->phase = CNOR_QEMU_EXPECT_PROTECTION;
        return CNOR_EXCEPTION_RESUME;
    }
    if (state->phase == CNOR_QEMU_EXPECT_PROTECTION && event->reason == CNOR_EXCEPTION_PROTECTION &&
        event->access == state->write_access && cnor_virtual_unmap(state->space, alias) &&
        cnor_virtual_map(state->space, alias, state->frame, CNOR_TRUE))
    {
        state->phase = CNOR_QEMU_EXCEPTION_DONE;
        return CNOR_EXCEPTION_RESUME;
    }
    return CNOR_EXCEPTION_STOP;
}

cnor_bool_t
cnor_qemu_fault_probe(cnor_virtual_t *space, cnor_uint64_t frame, cnor_uint64_t alias,
                      cnor_bool_t reports_direction, cnor_qemu_exception_attach_fn_t attach,
                      cnor_qemu_exception_detach_fn_t detach)
{
    cnor_exception_dispatcher_t dispatcher;
    cnor_qemu_exception_t state = {
        space,
        frame,
        alias,
        reports_direction ? CNOR_EXCEPTION_ACCESS_READ : CNOR_EXCEPTION_ACCESS_UNKNOWN,
        reports_direction ? CNOR_EXCEPTION_ACCESS_WRITE : CNOR_EXCEPTION_ACCESS_UNKNOWN,
        CNOR_QEMU_EXPECT_MISSING};
    cnor_virtual_mapping_t mapping;
    if (!attach || !detach || cnor_virtual_lookup(space, alias, &mapping) ||
        !cnor_exception_init(&dispatcher, resolve, &state) || !attach(&dispatcher))
    {
        return CNOR_FALSE;
    }

    volatile cnor_uint32_t *physical_word =
        (volatile cnor_uint32_t *)(cnor_uintptr_t)(frame + CNOR_QEMU_VIRTUAL_OFFSET);
    volatile cnor_uint32_t *alias_word =
        (volatile cnor_uint32_t *)(cnor_uintptr_t)(alias + CNOR_QEMU_VIRTUAL_OFFSET);
    *physical_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;

    /* The CPU retries this load after the policy installs a read-only mapping. */
    cnor_uint32_t value = *alias_word;
    cnor_bool_t ok =
        value == CNOR_QEMU_MEMORY_PATTERN_FIRST && state.phase == CNOR_QEMU_EXPECT_PROTECTION;
    if (ok)
    {
        /* Native supervisor write protection must cause a real fault. */
        *alias_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
        ok = *physical_word == CNOR_QEMU_MEMORY_PATTERN_SECOND &&
             state.phase == CNOR_QEMU_EXCEPTION_DONE;
    }
    detach();
    return cnor_virtual_unmap(space, alias) && ok;
}
