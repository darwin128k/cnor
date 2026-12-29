/**
 * @file
 * @brief Normalize x86 exception details without exposing native stack frames.
 */
#include "adapters/hardware/x86/exception/exception.h"
#include "adapters/hardware/x86/exception/layout.h"
#include "adapters/hardware/x86/interrupt/table.h"
#include <stddef.h>

/**
 * @brief Policy attached to the supported native gates on the current CPU.
 */
static cnor_exception_dispatcher_t *current;

bool
cnor_x86_exception_attach(cnor_exception_dispatcher_t *dispatcher)
{
    if (!dispatcher || !dispatcher->handler || current ||
        !cnor_x86_interrupt_gate(CNOR_X86_PAGE_FAULT_VECTOR, cnor_x86_page_fault_entry) ||
        !cnor_x86_interrupt_gate(CNOR_X86_BREAKPOINT_VECTOR, cnor_x86_breakpoint_entry))
    {
        return false;
    }
    current = dispatcher;
    return true;
}

void
cnor_x86_exception_detach(void)
{
    current = NULL;
}

bool
cnor_x86_page_fault_dispatch(uint32_t address, uint32_t instruction, uint32_t error)
{
    cnor_exception_event_t event = {CNOR_EXCEPTION_PAGE_FAULT,
                                    (error & CNOR_X86_FAULT_RESERVED)
                                        ? CNOR_EXCEPTION_TRANSLATION_INVALID
                                    : (error & CNOR_X86_FAULT_PRESENT) ? CNOR_EXCEPTION_PROTECTION
                                                                       : CNOR_EXCEPTION_NOT_PRESENT,
                                    (error & CNOR_X86_FAULT_EXECUTE) ? CNOR_EXCEPTION_ACCESS_EXECUTE
                                    : (error & CNOR_X86_FAULT_WRITE) ? CNOR_EXCEPTION_ACCESS_WRITE
                                                                     : CNOR_EXCEPTION_ACCESS_READ,
                                    instruction,
                                    address,
                                    (error & CNOR_X86_FAULT_USER) != 0};
    return cnor_exception_dispatch(current, &event) == CNOR_EXCEPTION_RESUME;
}

bool
cnor_x86_breakpoint_dispatch(uint32_t instruction, uint32_t selector)
{
    cnor_exception_event_t event = {CNOR_EXCEPTION_BREAKPOINT,
                                    CNOR_EXCEPTION_REASON_NONE,
                                    CNOR_EXCEPTION_ACCESS_NONE,
                                    instruction,
                                    0,
                                    (selector & CNOR_X86_SELECTOR_PRIVILEGE) != 0};
    return cnor_exception_dispatch(current, &event) == CNOR_EXCEPTION_RESUME;
}
