/**
 * @file
 * @brief Native stack preparation operation.
 */
#ifndef CNOR_TASK_STACK_PREPARE_H
#define CNOR_TASK_STACK_PREPARE_H

#include "cnor/task/stack/bootstrap.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Prepare a suspended native context to invoke the bootstrap.
 * @param[out] context Caller-owned native context storage.
 * @param[in,out] stack Low address of writable stack storage.
 * @param[in] size Stack size in bytes.
 * @param[in] bootstrap Required initial continuation.
 * @param[in,out] argument Borrowed continuation argument.
 * @return true on successful preparation, false for invalid storage.
 */
typedef cnor_bool_t (*cnor_stack_prepare_fn_t)(void *context, void *stack, cnor_size_t size,
                                               cnor_stack_bootstrap_fn_t bootstrap, void *argument);

#endif /* CNOR_TASK_STACK_PREPARE_H */
