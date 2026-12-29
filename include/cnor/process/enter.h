/**
 * @file
 * @brief Native user-mode execution boundary.
 */
#ifndef CNOR_PROCESS_ENTER_H
#define CNOR_PROCESS_ENTER_H
#include "cnor/process/session.h"

/**
 * @brief Enter user mode and return to the supervisor only after termination.
 * @param[in,out] session Running borrowed kernel session.
 * @param[in] entry User virtual entry.
 * @param[in] stack User virtual exclusive stack top.
 * @return true if entered and returned, false if entry was refused.
 */
typedef bool (*cnor_process_enter_fn_t)(cnor_process_session_t *session, uintptr_t entry,
                                        uintptr_t stack);
#endif
