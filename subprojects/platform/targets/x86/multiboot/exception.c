/**
 * @file
 * @brief Compose the shared page fault probe and the native x86 breakpoint.
 */
#include "targets/x86/multiboot/exception.h"
#include "targets/qemu/memory/fault.h"
#include "targets/qemu/memory/layout.h"
#include "adapters/hardware/x86/exception/exception.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Accept only the expected supervisor breakpoint.
 * @param[in,out] context Writable completion flag.
 * @param[in] event Current normalized synchronous exception.
 * @return RESUME for the expected breakpoint, otherwise STOP.
 */
static cnor_exception_action_t
breakpoint(void *context, const cnor_exception_event_t *event)
{
    volatile bool *seen = context;
    if (*seen || event->user_mode || !event->instruction ||
        event->kind != CNOR_EXCEPTION_BREAKPOINT)
    {
        return CNOR_EXCEPTION_STOP;
    }
    *seen = true;
    return CNOR_EXCEPTION_RESUME;
}

bool
cnor_qemu_exception_test(cnor_virtual_t *space, uint64_t frame)
{
    if (!cnor_qemu_fault_probe(space, frame, CNOR_QEMU_VIRTUAL_ALIAS, true,
                               cnor_x86_exception_attach, cnor_x86_exception_detach) ||
        !cnor_qemu_fault_probe(space, frame, CNOR_QEMU_FAULT_ALIAS, true, cnor_x86_exception_attach,
                               cnor_x86_exception_detach))
    {
        return false;
    }
    bool seen = false;
    cnor_exception_dispatcher_t dispatcher;
    if (!cnor_exception_init(&dispatcher, breakpoint, &seen) ||
        !cnor_x86_exception_attach(&dispatcher))
    {
        return false;
    }
    cnor_x86_breakpoint_probe();
    cnor_x86_exception_detach();
    return seen;
}
