/**
 * @file
 * @brief Register-only portable system call request.
 */
#ifndef CNOR_SYSCALL_REQUEST_H
#define CNOR_SYSCALL_REQUEST_H
#include <stdint.h>

/**
 * @brief System call number and two scalar arguments.
 *
 * The initial ABI passes no user pointers to kernel handlers.
 */
struct cnor_syscall_request
{
    /**
     * @brief Requested operation number.
     */
    uint32_t number;
    /**
     * @brief First scalar argument.
     */
    uint32_t first;
    /**
     * @brief Second scalar argument.
     */
    uint32_t second;
};
/**
 * @brief Alias for one system call request.
 */
typedef struct cnor_syscall_request cnor_syscall_request_t;
#endif
