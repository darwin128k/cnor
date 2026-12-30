/**
 * @file
 * @brief Shared native module lifecycle proof, independent of board and file source.
 */
#ifndef CNOR_QEMU_MODULE_PROBE_H
#define CNOR_QEMU_MODULE_PROBE_H
#include "cnor/module/image/backend.h"
#include "targets/qemu/module/visit.h"

/**
 * @brief Execute a separately linked module from a temporary VFS source.
 * @param[in] boot Valid boot information retained through shutdown.
 * @param[in] backend Live exclusive code backend.
 * @param[in] mount Required source mount visitor.
 * @param[in] path Canonical native source file path.
 * @return true after actual start, lease/dependency checks, unmount and unload.
 */
bool
cnor_qemu_module_probe(const cnor_boot_info_t *boot, const cnor_module_image_backend_t *backend,
                       cnor_qemu_module_mount_fn_t mount, const char *path);
#endif
