/**
 * @file
 * @brief Native x86 user-mode execution and trap boundary.
 */
#ifndef CNOR_X86_PROCESS_H
#define CNOR_X86_PROCESS_H

#include "cnor/process.h"
#include "adapters/hardware/x86/process/context.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Enter one prepared user continuation with masked interrupts.
 * @param[in,out] session Running borrowed kernel session.
 * @param[in] entry User virtual entry.
 * @param[in] stack User virtual exclusive stack top.
 * @param[in] resume Restore the saved continuation instead of starting a new one.
 * @return true on return from a native trap, false if entry was refused.
 */
cnor_bool_t
cnor_x86_process_enter(cnor_process_session_t *session, cnor_uintptr_t entry, cnor_uintptr_t stack,
                       cnor_bool_t resume);

/**
 * @brief Translate native user register arguments and set return registers.
 * @param[in,out] frame Saved general register frame on a trusted kernel stack.
 * @return true if the user continuation should resume.
 */
cnor_bool_t
cnor_x86_process_dispatch(cnor_uint32_t *frame);

/**
 * @brief Apply timer policy and save the complete interrupted user frame.
 * @param[in] frame Trusted native interrupt frame.
 * @return true to return to the suspended supervisor continuation.
 */
cnor_bool_t
cnor_x86_process_interrupt(cnor_uint32_t *frame);

/**
 * @brief Record a user-mode hardware memory fault.
 * @param[in] address Faulting virtual address.
 * @param[in] status Native fault status.
 * @return true when the active user session has been terminated.
 */
cnor_bool_t
cnor_x86_process_fault(cnor_uint32_t address, cnor_uint32_t status);

/**
 * @brief Native entry into a prepared user continuation.
 * @param[in] frame Trusted native user register continuation.
 */
void
cnor_x86_process_enter_native(const cnor_uint32_t *frame);

/**
 * @brief Native user-call gate, never invoked as an ordinary function.
 */
void
cnor_x86_process_trap_entry(void);

/**
 * @brief Restore the suspended supervisor continuation after user termination.
 */
void
cnor_x86_process_return(void);

#endif /* CNOR_X86_PROCESS_H */
