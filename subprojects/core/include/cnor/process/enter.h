/**
 * @file
 * @brief Native user-mode execution boundary.
 */
#ifndef CNOR_PROCESS_ENTER_H
#define CNOR_PROCESS_ENTER_H

#include "cnor/process/session.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Enter or resume user mode and return after suspension or termination.
 * @param[in,out] session Running borrowed kernel session.
 * @param[in] entry User virtual entry.
 * @param[in] stack User virtual exclusive stack top.
 * @param[in] resume Restore saved native registers instead of starting at entry.
 * @return true if entered and returned, false if entry was refused.
 */
typedef cnor_bool_t (*cnor_process_enter_fn_t)(cnor_process_session_t *session,
                                               cnor_uintptr_t entry, cnor_uintptr_t stack,
                                               cnor_bool_t resume);

#endif /* CNOR_PROCESS_ENTER_H */
