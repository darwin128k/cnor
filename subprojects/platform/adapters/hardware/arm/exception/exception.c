/**
 * @file
 * @brief Normalize ARM926 data aborts without exposing banked register frames.
 */
#include "adapters/hardware/arm/exception/exception.h"
#include "adapters/hardware/arm/exception/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Borrowed synchronous exception policy on the current CPU.
 */
static cnor_exception_dispatcher_t *current;

cnor_bool_t
cnor_arm_exception_attach(cnor_exception_dispatcher_t *dispatcher)
{
    if (!dispatcher || !dispatcher->handler || current)
    {
        return CNOR_FALSE;
    }
    current = dispatcher;
    return CNOR_TRUE;
}

void
cnor_arm_exception_detach(void)
{
    current = CNOR_NULL;
}

cnor_uint32_t
cnor_arm_data_abort_resume(cnor_uint32_t address, cnor_uint32_t instruction, cnor_uint32_t status)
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
        return 0;
    }
    cnor_exception_event_t event = {CNOR_EXCEPTION_PAGE_FAULT,
                                    reason,
                                    CNOR_EXCEPTION_ACCESS_UNKNOWN,
                                    instruction,
                                    address,
                                    CNOR_FALSE};
    cnor_uint64_t resume = cnor_exception_resume_address(current, &event);
    return resume <= CNOR_UINT32_MAX && !(resume & (CNOR_ARM_EXCEPTION_PC_ALIGNMENT - 1u))
               ? (cnor_uint32_t)resume
               : 0;
}
