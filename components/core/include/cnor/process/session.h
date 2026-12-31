/**
 * @file
 * @brief Caller-owned serialized user execution session.
 */
#ifndef CNOR_PROCESS_SESSION_H
#define CNOR_PROCESS_SESSION_H

#include "cnor/process/outcome.h"
#include "cnor/process/image.h"
#include "cnor/syscall.h"
#include "cnor/exception/reason.h"
#include "cnor/types/numeric.h"

/**
 * @brief Kernel-owned user session; native entries forward traps to it.
 */
struct cnor_process_session
{
    /**
     * @brief Borrowed immutable image while running or suspended; otherwise NULL.
     */
    const cnor_process_image_t *image;
    /**
     * @brief Borrowed dispatcher while running or suspended.
     */
    cnor_syscall_t *calls;
    /**
     * @brief Lifecycle outcome.
     */
    cnor_process_outcome_t outcome;
    /**
     * @brief Explicit user exit code.
     */
    cnor_uint32_t exit_code;
    /**
     * @brief Faulting address if a user access terminated the session.
     */
    cnor_uint64_t fault_address;
    /**
     * @brief Reported fault reason.
     */
    cnor_exception_reason_t fault_reason;
};
/**
 * @brief Alias for a serialized user execution session.
 */
typedef struct cnor_process_session cnor_process_session_t;

#endif /* CNOR_PROCESS_SESSION_H */
