/**
 * @file
 * @brief Prove synchronous fault handling through actual CPU retries.
 */
#include "targets/x86/multiboot/exception.h"
#include "targets/x86/multiboot/layout.h"
#include "adapters/hardware/x86/exception/exception.h"

/**
 * @brief Exact expected order of the three synchronous events.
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
     * @brief Awaiting an explicit breakpoint trap.
     */
    CNOR_QEMU_EXPECT_BREAKPOINT,
    /**
     * @brief All three events were handled.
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
    uint64_t frame;
    /**
     * @brief Next expected event, changed asynchronously by the native exception entry.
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
 * @return RESUME after a verified fix or breakpoint, otherwise STOP.
 */
static cnor_exception_action_t
resolve(void *context, const cnor_exception_event_t *event)
{
    cnor_qemu_exception_t *state = context;
    uint64_t alias = CNOR_QEMU_VIRTUAL_ALIAS;
    if (event->user_mode || !event->instruction)
    {
        return CNOR_EXCEPTION_STOP;
    }
    if (state->phase == CNOR_QEMU_EXPECT_BREAKPOINT && event->kind == CNOR_EXCEPTION_BREAKPOINT)
    {
        state->phase = CNOR_QEMU_EXCEPTION_DONE;
        return CNOR_EXCEPTION_RESUME;
    }
    if (event->kind != CNOR_EXCEPTION_PAGE_FAULT ||
        event->address != alias + CNOR_QEMU_VIRTUAL_OFFSET)
    {
        return CNOR_EXCEPTION_STOP;
    }
    if (state->phase == CNOR_QEMU_EXPECT_MISSING && event->reason == CNOR_EXCEPTION_NOT_PRESENT &&
        event->access == CNOR_EXCEPTION_ACCESS_READ &&
        cnor_virtual_map(state->space, alias, state->frame, false))
    {
        state->phase = CNOR_QEMU_EXPECT_PROTECTION;
        return CNOR_EXCEPTION_RESUME;
    }
    if (state->phase == CNOR_QEMU_EXPECT_PROTECTION && event->reason == CNOR_EXCEPTION_PROTECTION &&
        event->access == CNOR_EXCEPTION_ACCESS_WRITE && cnor_virtual_unmap(state->space, alias) &&
        cnor_virtual_map(state->space, alias, state->frame, true))
    {
        state->phase = CNOR_QEMU_EXPECT_BREAKPOINT;
        return CNOR_EXCEPTION_RESUME;
    }
    return CNOR_EXCEPTION_STOP;
}

bool
cnor_qemu_exception_test(cnor_virtual_t *space, uint64_t frame)
{
    cnor_exception_dispatcher_t dispatcher;
    cnor_qemu_exception_t state = {space, frame, CNOR_QEMU_EXPECT_MISSING};
    cnor_virtual_mapping_t mapping;
    uint64_t alias = CNOR_QEMU_VIRTUAL_ALIAS;
    if (cnor_virtual_lookup(space, alias, &mapping) ||
        !cnor_exception_init(&dispatcher, resolve, &state) ||
        !cnor_x86_exception_attach(&dispatcher))
    {
        return false;
    }

    volatile uint32_t *physical_word =
        (volatile uint32_t *)(uintptr_t)(frame + CNOR_QEMU_VIRTUAL_OFFSET);
    volatile uint32_t *alias_word =
        (volatile uint32_t *)(uintptr_t)(alias + CNOR_QEMU_VIRTUAL_OFFSET);
    *physical_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;

    /* The CPU retries this load after the policy installs a read-only mapping. */
    uint32_t value = *alias_word;
    bool ok = value == CNOR_QEMU_MEMORY_PATTERN_FIRST && state.phase == CNOR_QEMU_EXPECT_PROTECTION;
    if (ok)
    {
        /* CR0.WP makes this write fault even from the supervisor. */
        *alias_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
        ok = *physical_word == CNOR_QEMU_MEMORY_PATTERN_SECOND &&
             state.phase == CNOR_QEMU_EXPECT_BREAKPOINT;
    }
    if (ok)
    {
        cnor_x86_breakpoint_probe();
        ok = state.phase == CNOR_QEMU_EXCEPTION_DONE;
    }
    cnor_x86_exception_detach();
    return cnor_virtual_unmap(space, alias) && ok;
}
