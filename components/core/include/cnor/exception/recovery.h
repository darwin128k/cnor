/**
 * @file
 * @brief One-shot explicit supervisor fault continuation.
 */
#ifndef CNOR_EXCEPTION_RECOVERY_H
#define CNOR_EXCEPTION_RECOVERY_H

#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Trusted exact fault address and instruction pair with a known continuation.
 * Never infer instruction lengths or redirect arbitrary faults.
 */
struct cnor_exception_recovery
{
    /**
     * @brief True only while one controlled recovery is armed.
     */
    lh_bool_t armed;
    /**
     * @brief Exact virtual address expected to reject the write.
     */
    lh_uint64_t address;
    /**
     * @brief Exact faulting instruction address.
     */
    lh_uint64_t instruction;
    /**
     * @brief Native continuation instruction after the rejected access.
     */
    lh_uint64_t continuation;
};
/**
 * @brief Alias for one guarded continuation.
 */
typedef struct cnor_exception_recovery cnor_exception_recovery_t;

#endif /* CNOR_EXCEPTION_RECOVERY_H */
