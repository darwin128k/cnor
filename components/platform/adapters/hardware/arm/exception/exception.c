/**
 * @file
 * @brief Normalize ARM926 data aborts without exposing banked register frames.
 */
#include "adapters/hardware/arm/exception/exception.h"
#include "adapters/hardware/arm/exception/layout.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Borrowed synchronous exception policy on the current CPU.
 */
static cnor_exception_dispatcher_t *current;

lh_bool_t
cnor_arm_exception_attach(cnor_exception_dispatcher_t *dispatcher)
{
    if (!dispatcher || !dispatcher->handler || current)
    {
        return lh_bool_false;
    }
    current = dispatcher;
    return lh_bool_true;
}

void
cnor_arm_exception_detach(void)
{
    current = lh_null;
}

lh_u32_t
cnor_arm_data_abort_resume(lh_u32_t address, lh_u32_t instruction, lh_u32_t status)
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
                                    lh_bool_false};
    lh_u64_t resume = cnor_exception_resume_address(current, &event);
    return resume <= LH_U32_T_MAX && !(resume & (CNOR_ARM_EXCEPTION_PC_ALIGNMENT - 1u))
               ? (lh_u32_t)resume
               : 0;
}
