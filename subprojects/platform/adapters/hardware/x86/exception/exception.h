/**
 * @file
 * @brief Native bridge for page faults and breakpoint traps.
 */
#ifndef CNOR_X86_EXCEPTION_H
#define CNOR_X86_EXCEPTION_H

#include "cnor/exception.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Attach a policy and install supported native gates.
 * @param[in,out] dispatcher Initialized borrowed policy, live until detach.
 * @return true if attached, false for invalid state or gate installation failure.
 *
 * Requires initialized descriptor tables and masked interrupts on one CPU.
 */
cnor_bool_t
cnor_x86_exception_attach(cnor_exception_dispatcher_t *dispatcher);

/**
 * @brief Detach the policy; future supported exceptions stop execution.
 */
void
cnor_x86_exception_detach(void);

/**
 * @brief Decode the native page-fault frame and dispatch the portable event.
 * @param[in] address Faulting linear address from CR2.
 * @param[in] instruction Saved EIP.
 * @param[in] error Native error code.
 * @return Permitted nonzero native continuation, or zero to stop.
 */
cnor_uint32_t
cnor_x86_page_fault_resume(cnor_uint32_t address, cnor_uint32_t instruction, cnor_uint32_t error);

/**
 * @brief Dispatch the native breakpoint trap.
 * @param[in] instruction Saved continuation EIP.
 * @param[in] selector Saved CS selector.
 * @return true only if the policy permits continuation.
 */
cnor_bool_t
cnor_x86_breakpoint_dispatch(cnor_uint32_t instruction, cnor_uint32_t selector);

/**
 * @brief Native page-fault gate entry; never call as an ordinary function.
 */
void
cnor_x86_page_fault_entry(void);

/**
 * @brief Native breakpoint gate entry; never call as an ordinary function.
 */
void
cnor_x86_breakpoint_entry(void);

/**
 * @brief Execute a breakpoint instruction and return only if the policy resumes it.
 */
void
cnor_x86_breakpoint_probe(void);

#endif /* CNOR_X86_EXCEPTION_H */
