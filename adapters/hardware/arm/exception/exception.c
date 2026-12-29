/**
 * @file
 * @brief Normalize ARM926 data aborts without exposing banked register frames.
 */
#include "adapters/hardware/arm/exception/exception.h"
#include "adapters/hardware/arm/exception/layout.h"
#include <stddef.h>

/**
 * @brief Borrowed synchronous exception policy on the current CPU.
 */
static cnor_exception_dispatcher_t *current;

bool
cnor_arm_exception_attach(cnor_exception_dispatcher_t *dispatcher)
{
    if (!dispatcher || !dispatcher->handler || current)
    {
        return false;
    }
    current = dispatcher;
    return true;
}

void
cnor_arm_exception_detach(void)
{
    current = NULL;
}

bool
cnor_arm_data_abort_dispatch(uint32_t address, uint32_t instruction, uint32_t status)
{
    cnor_exception_reason_t reason;
    switch (status & CNOR_ARM_FAULT_STATUS_MASK)
    {
    case CNOR_ARM_FAULT_SECTION_TRANSLATION:
    case CNOR_ARM_FAULT_PAGE_TRANSLATION:
        reason = CNOR_EXCEPTION_NOT_PRESENT;
        break;
    case CNOR_ARM_FAULT_SECTION_PERMISSION:
    case CNOR_ARM_FAULT_PAGE_PERMISSION:
        reason = CNOR_EXCEPTION_PROTECTION;
        break;
    default:
        return false;
    }
    cnor_exception_event_t event = {CNOR_EXCEPTION_PAGE_FAULT,
                                    reason,
                                    CNOR_EXCEPTION_ACCESS_UNKNOWN,
                                    instruction,
                                    address,
                                    false};
    return cnor_exception_dispatch(current, &event) == CNOR_EXCEPTION_RESUME;
}
