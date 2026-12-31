/**
 * @file
 * @brief Temporary read-only extent mount of the independently compiled module file.
 */
#include "targets/qemu/module/ram.h"
#include "targets/qemu/module/probe.h"
#include "adapters/storage/ramdisk/ramdisk.h"
#include "adapters/storage/extent/extent.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Native logical block size for the padded image.
 */
#ifndef CNOR_QEMU_MODULE_RAM_BLOCK
#    define CNOR_QEMU_MODULE_RAM_BLOCK 16u

#endif /* CNOR_QEMU_MODULE_RAM_BLOCK */
/**
 * @brief Independently generated raw module file.
 */
extern cnor_uint8_t cnor_qemu_module_blob[];
/**
 * @brief Exact file end, before media padding.
 */
extern cnor_uint8_t cnor_qemu_module_blob_end[];
/**
 * @brief Aligned logical media end.
 */
extern cnor_uint8_t cnor_qemu_module_media_end[];

#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
/**
 * @brief Independently generated provider file.
 */
extern cnor_uint8_t cnor_qemu_provider_blob[];
/**
 * @brief Exact provider file end, before media padding.
 */
extern cnor_uint8_t cnor_qemu_provider_blob_end[];

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */

/**
 * @brief Visit a temporary immutable mount of separately built files.
 * @param[in] visitor Required operation.
 * @param[in,out] context Trusted visitor state.
 * @return true after successful visit and unmount.
 */
static cnor_bool_t
mount_source(cnor_qemu_module_visitor_fn_t visitor, void *context)
{
    cnor_size_t size =
        (cnor_uintptr_t)cnor_qemu_module_blob_end - (cnor_uintptr_t)cnor_qemu_module_blob;
    cnor_size_t media_size =
        (cnor_uintptr_t)cnor_qemu_module_media_end - (cnor_uintptr_t)cnor_qemu_module_blob;
    cnor_ramdisk_t disk;
    cnor_extent_t volume;
    cnor_extent_entry_t entries[] = {
        {"runtime.cnm", 0, size, size, CNOR_FALSE},
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
        {"provider.cnm",
         (cnor_uintptr_t)cnor_qemu_provider_blob - (cnor_uintptr_t)cnor_qemu_module_blob,
         (cnor_uintptr_t)cnor_qemu_provider_blob_end - (cnor_uintptr_t)cnor_qemu_provider_blob,
         (cnor_uintptr_t)cnor_qemu_provider_blob_end - (cnor_uintptr_t)cnor_qemu_provider_blob,
         CNOR_FALSE},

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    };
    cnor_uint8_t sector[CNOR_QEMU_MODULE_RAM_BLOCK];
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount;
    cnor_vfs_mount_t *slots[1];
    mount.owner = CNOR_NULL;
    if (!cnor_ramdisk_init(&disk, cnor_qemu_module_blob, media_size, CNOR_QEMU_MODULE_RAM_BLOCK,
                           CNOR_FALSE) ||
        !cnor_extent_init(&volume, &disk.block, entries, sizeof(entries) / sizeof(entries[0]),
                          sector, sizeof(sector)) ||
        !cnor_vfs_init(&vfs, slots, 1) || !cnor_vfs_mount(&vfs, &mount, "module", &volume.fs))
    {
        return CNOR_FALSE;
    }
    cnor_bool_t ok = visitor(context, &vfs);
    return cnor_vfs_unmount(&mount) && ok;
}

cnor_bool_t
cnor_qemu_module_ram_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space)
{
    return cnor_qemu_module_probe(boot, space, mount_source, "/module/runtime.cnm",
                                  "/module/provider.cnm");
}
