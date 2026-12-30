/**
 * @file
 * @brief Normalized synchronous exception event.
 */
#ifndef CNOR_EXCEPTION_EVENT_H
#define CNOR_EXCEPTION_EVENT_H
#include <stdbool.h>
#include <stdint.h>
#include "cnor/exception/kind.h"
#include "cnor/exception/reason.h"
#include "cnor/exception/access.h"

/**
 * @brief Borrowed exception description, not a native register frame.
 */
struct cnor_exception_event
{
    /**
     * @brief Normalized exception category.
     */
    cnor_exception_kind_t kind;
    /**
     * @brief Reported reason.
     */
    cnor_exception_reason_t reason;
    /**
     * @brief Attempted access, when applicable.
     */
    cnor_exception_access_t access;
    /**
     * @brief Saved continuation instruction address; on a page fault, the faulting instruction.
     */
    uint64_t instruction;
    /**
     * @brief Faulting virtual byte address for page faults; zero for breakpoints.
     */
    uint64_t address;
    /**
     * @brief Whether the event originated in user mode.
     */
    bool user_mode;
};
/**
 * @brief Alias for a normalized exception event.
 */
typedef struct cnor_exception_event cnor_exception_event_t;
#endif
