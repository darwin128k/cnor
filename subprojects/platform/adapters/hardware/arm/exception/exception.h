/**
 * @file
 * @brief ARM926 bridge for synchronous data-abort exceptions.
 */
#ifndef CNOR_ARM_EXCEPTION_H
#define CNOR_ARM_EXCEPTION_H

#include "cnor/exception.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Attach a policy to native data aborts on this processor.
 * @param[in,out] dispatcher Initialized borrowed policy, live until detach.
 * @return true on attachment, false for invalid state or an existing policy.
 *
 * Requires installed native vectors and masked IRQs on one CPU.
 */
cnor_bool_t
cnor_arm_exception_attach(cnor_exception_dispatcher_t *dispatcher);

/**
 * @brief Detach the policy; subsequent data aborts stop execution.
 */
void
cnor_arm_exception_detach(void);

/**
 * @brief Decode the native page-fault details and dispatch a portable event.
 * @param[in] address Faulting virtual address (CP15 FAR, with FCSE disabled).
 * @param[in] instruction Corrected faulting instruction address.
 * @param[in] status CP15 data fault status.
 * @return Permitted nonzero native continuation, or zero to stop.
 *
 * Called in abort mode for a supervisor-mode fault with IRQs masked.
 * ARM926 does not report the access direction in its fault status.
 */
cnor_uint32_t
cnor_arm_data_abort_resume(cnor_uint32_t address, cnor_uint32_t instruction, cnor_uint32_t status);

/**
 * @brief Native data-abort vector entry; never call as an ordinary function.
 */
void
cnor_arm_data_abort_entry(void);
/**
 * @brief Native prefetch-abort entry; terminates a faulting user continuation.
 */
void
cnor_arm_prefetch_abort_entry(void);

#endif /* CNOR_ARM_EXCEPTION_H */
