/**
 * @file
 * @brief Test-source mount and visitor contracts.
 */
#ifndef CNOR_QEMU_MODULE_VISIT_H
#define CNOR_QEMU_MODULE_VISIT_H

#include "cnor/vfs.h"
#include "cnor/types/boolean.h"

/**
 * @brief Visit a temporary source namespace, closing native files before return.
 * @param[in,out] context Trusted operation state.
 * @param[in,out] vfs Borrowed live VFS namespace.
 * @return true on successful synchronous operation.
 */
typedef cnor_bool_t (*cnor_qemu_module_visitor_fn_t)(void *context, cnor_vfs_t *vfs);

/**
 * @brief Mount a test source for one visitor and release it before returning.
 * @param[in] visitor Required operation callback.
 * @param[in,out] context Trusted visitor state.
 * @return true after successful visit and complete source teardown.
 */
typedef cnor_bool_t (*cnor_qemu_module_mount_fn_t)(cnor_qemu_module_visitor_fn_t visitor,
                                                   void *context);

#endif /* CNOR_QEMU_MODULE_VISIT_H */
