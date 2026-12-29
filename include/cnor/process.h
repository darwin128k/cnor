/**
 * @file
 * @brief Optional isolated user-mode execution mechanism.
 */
#ifndef CNOR_PROCESS_H
#define CNOR_PROCESS_H
#include "cnor/process/enter.h"
#include "cnor/memory/space.h"

/**
 * @brief Initialize an inactive session before its first use.
 * @param[out] session Writable session, not currently executing.
 * @return true on success, false for null.
 */
bool
cnor_process_init(cnor_process_session_t *session);

/**
 * @brief Select the image, enter user mode and restore the prior address space.
 * @param[in,out] session Initialized inactive session.
 * @param[in,out] cpu Initialized serialized native address-space selector.
 * @param[in] image Borrowed prepared image, live until return.
 * @param[in,out] calls Borrowed initialized system call dispatcher.
 * @param[in] enter Native entry operation.
 * @return true for explicitly exited or faulted user code with restored selection.
 *
 * Requires masked IRQs and one CPU. The initial mechanism runs one user
 * continuation at a time; it does not yet schedule them preemptively.
 */
bool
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
bool
cnor_process_trap(cnor_process_session_t *session, const cnor_syscall_request_t *request,
                  cnor_syscall_result_t *result);

/**
 * @brief Terminate a running user session after a valid access fault.
 * @param[in,out] session Running session.
 * @param[in] address Faulting address.
 * @param[in] reason Normalized memory fault reason.
 * @return true if recorded and supervisor continuation may be restored.
 */
bool
cnor_process_fault(cnor_process_session_t *session, uint64_t address,
                   cnor_exception_reason_t reason);
#endif
