/**
 * @file
 * @brief Terminal process notification and external-resource detachment.
 */
#ifndef CNOR_PROCESS_INSTANCE_DETACH_H
#define CNOR_PROCESS_INSTANCE_DETACH_H

#include "cnor/process/image.h"
#include "cnor/types/boolean.h"

/**
 * @brief Detach process-owned notifications before any private memory is released.
 * @param[in,out] context Borrowed external notification and resource owner.
 * @param[in] image Inactive terminal image.
 * @return true when no producer can reference the process, false to retry.
 *
 * The callback must close owned mailboxes, cancel alarms and remove routing
 * references as applicable. It must be retry-safe, and runs before frame and
 * native-storage reclamation. It may not resume or register this process.
 */
typedef cnor_bool_t (*cnor_process_detach_fn_t)(void *context, const cnor_process_image_t *image);

#endif /* CNOR_PROCESS_INSTANCE_DETACH_H */
