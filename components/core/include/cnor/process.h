/**
 * @file
 * @brief Optional isolated user-mode execution mechanism.
 */
#ifndef CNOR_PROCESS_H
#define CNOR_PROCESS_H

#include "cnor/process/enter.h"
#include "cnor/memory/space.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an inactive session before its first use.
 * @param[out] session Writable session, not currently executing.
 * @return true on success, false for null.
 */
cnor_bool_t
cnor_process_init(cnor_process_session_t *session);

/**
 * @brief Select the image, execute one user interval and restore the prior address space.
 * @param[in,out] session Initialized inactive or suspended session.
 * @param[in,out] cpu Initialized serialized native address-space selector.
 * @param[in] image Borrowed immutable image and exclusive continuation, live across suspension.
 * @param[in,out] calls Borrowed initialized system call dispatcher, live across suspension.
 * @param[in] enter Native entry operation.
 * @return true for suspended, exited or faulted user code with restored selection.
 *
 * Requires masked IRQs and one CPU. A suspended session must resume with the
 * same image and dispatcher; do not modify mappings or continuation while suspended.
 * Native storage belongs exclusively to this image. Interrupt-driven suspension
 * requires a prepared native IRQ boundary and an explicit interrupt policy.
 */
cnor_bool_t
cnor_process_run(cnor_process_session_t *session, cnor_space_t *cpu,
                 const cnor_process_image_t *image, cnor_syscall_t *calls,
                 cnor_process_enter_fn_t enter);

/**
 * @brief Dispatch a system call from the currently running image.
 * @param[in,out] session Running session.
 * @param[in] request Borrowed untrusted request.
 * @param[out] result Writable scalar result.
 * @return true to resume user execution; false to leave it.
 */
cnor_bool_t
cnor_process_trap(cnor_process_session_t *session, const cnor_syscall_request_t *request,
                  cnor_syscall_result_t *result);

/**
 * @brief Apply the active user image's interrupt policy after timer acknowledgment.
 * @param[in,out] session Running user session.
 * @return true to save the native frame and return to the scheduler.
 *
 * Called only with IRQ delivery masked. No native register layouts are required.
 */
cnor_bool_t
cnor_process_interrupt(cnor_process_session_t *session);

/**
 * @brief Terminate a running user session after a valid access fault.
 * @param[in,out] session Running session.
 * @param[in] address Faulting address.
 * @param[in] reason Normalized memory fault reason.
 * @return true if recorded and supervisor continuation may be restored.
 */
cnor_bool_t
cnor_process_fault(cnor_process_session_t *session, cnor_uint64_t address,
                   cnor_exception_reason_t reason);

#endif /* CNOR_PROCESS_H */
