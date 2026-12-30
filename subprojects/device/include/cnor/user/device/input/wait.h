/**
 * @file
 * @brief Optional user input wait bridge, separate from the nonblocking operation.
 */
#ifndef CNOR_USER_DEVICE_INPUT_WAIT_H
#define CNOR_USER_DEVICE_INPUT_WAIT_H

#include "cnor/user/service/wait.h"

/**
 * @brief Wait through the trusted source's exclusive scheduler binding.
 * @param[in,out] context Trusted initialized cnor_input_wait_t binding.
 * @param[in] provider Exact leased input source.
 * @return Ready, denied or registered blocking disposition.
 */
cnor_syscall_result_t
cnor_user_device_input_wait(void *context, const void *provider);

#endif /* CNOR_USER_DEVICE_INPUT_WAIT_H */
