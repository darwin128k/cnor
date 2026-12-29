/**
 * @file
 * @brief Native user-mode execution boundary.
 */
#ifndef CNOR_PROCESS_ENTER_H
#define CNOR_PROCESS_ENTER_H
#include "cnor/process/session.h"

/**
 * @brief Enter or resume user mode and return after suspension or termination.
 * @param[in,out] session Running borrowed kernel session.
 * @param[in] entry User virtual entry.
 * @param[in] stack User virtual exclusive stack top.
 * @param[in] resume Restore saved native registers instead of starting at entry.
 * @return true if entered and returned, false if entry was refused.
 */
typedef bool (*cnor_process_enter_fn_t)(cnor_process_session_t *session, uintptr_t entry,
                                        uintptr_t stack, bool resume);
#endif
