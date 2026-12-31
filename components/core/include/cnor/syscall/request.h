/**
 * @file
 * @brief Register-only portable system call request.
 */
#ifndef CNOR_SYSCALL_REQUEST_H
#define CNOR_SYSCALL_REQUEST_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief System call number and two scalar arguments.
 *
 * Arguments are untrusted scalar words. An operation that interprets a word
 * as a user address must validate its full range before accessing it.
 */
struct cnor_syscall_request
{
    /**
     * @brief Requested operation number.
     */
    lh_uint32_t number;
    /**
     * @brief First scalar argument.
     */
    lh_uint32_t first;
    /**
     * @brief Second scalar argument.
     */
    lh_uint32_t second;
};
/**
 * @brief Alias for one system call request.
 */
typedef struct cnor_syscall_request cnor_syscall_request_t;

#endif /* CNOR_SYSCALL_REQUEST_H */
