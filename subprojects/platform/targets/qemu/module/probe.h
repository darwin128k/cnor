/**
 * @file
 * @brief Shared native module lifecycle proof, independent of board and file source.
 */
#ifndef CNOR_QEMU_MODULE_PROBE_H
#define CNOR_QEMU_MODULE_PROBE_H

#include "cnor/boot/info.h"
#include "cnor/memory/virtual.h"
#include "targets/qemu/module/visit.h"
#include "cnor/types/boolean.h"

/**
 * @brief Execute independently linked modules from a temporary VFS source.
 * @param[in] boot Valid boot information retained through shutdown.
 * @param[in,out] space Active exclusive identity space, null for flat mode.
 * @param[in] mount Required source mount visitor.
 * @param[in] path Canonical driver file path.
 * @param[in] provider_path Independent provider file path; unused in unsigned profile.
 * @return true after actual start, lease/dependency checks, unmount and unload.
 */
cnor_bool_t
cnor_qemu_module_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space,
                       cnor_qemu_module_mount_fn_t mount, const char *path,
                       const char *provider_path);

#endif /* CNOR_QEMU_MODULE_PROBE_H */
