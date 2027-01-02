/**
 * @file
 * @brief Temporary read-only extent mount of the independently compiled module file.
 */
#include "targets/qemu/module/ram.h"
#include "targets/qemu/module/probe.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Native logical block size for the padded image.
 */
#ifndef CNOR_QEMU_MODULE_RAM_BLOCK
#    define CNOR_QEMU_MODULE_RAM_BLOCK 16u
#endif /* CNOR_QEMU_MODULE_RAM_BLOCK */
/**
 * @brief Independently generated raw module file.
 */
extern lh_u8_t cnor_qemu_module_blob[];
/**
 * @brief Exact file end, before media padding.
 */
extern lh_u8_t cnor_qemu_module_blob_end[];
/**
 * @brief Aligned logical media end.
 */
extern lh_u8_t cnor_qemu_module_media_end[];

#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
/**
 * @brief Independently generated provider file.
 */
extern lh_u8_t cnor_qemu_provider_blob[];
/**
 * @brief Exact provider file end, before media padding.
 */
extern lh_u8_t cnor_qemu_provider_blob_end[];

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */

/**
 * @brief Visit a temporary immutable mount of separately built files.
 * @param[in] visitor Required operation.
 * @param[in,out] context Trusted visitor state.
 * @return true after successful visit and unmount.
 */
static lh_bool_t
mount_source(cnor_qemu_module_visitor_fn_t visitor, void *context)
{
    lh_usize_t size = (lh_uaddr_t)cnor_qemu_module_blob_end - (lh_uaddr_t)cnor_qemu_module_blob;
    lh_usize_t media_size =
        (lh_uaddr_t)cnor_qemu_module_media_end - (lh_uaddr_t)cnor_qemu_module_blob;
    cnor_fs_ramdisk_t disk;
    cnor_fs_extent_t volume;
    cnor_fs_extent_entry_t entries[] = {
        {"runtime.cnm", 0, size, size, lh_bool_false},
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
        {"provider.cnm", (lh_uaddr_t)cnor_qemu_provider_blob - (lh_uaddr_t)cnor_qemu_module_blob,
         (lh_uaddr_t)cnor_qemu_provider_blob_end - (lh_uaddr_t)cnor_qemu_provider_blob,
         (lh_uaddr_t)cnor_qemu_provider_blob_end - (lh_uaddr_t)cnor_qemu_provider_blob,
         lh_bool_false},

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    };
    lh_u8_t sector[CNOR_QEMU_MODULE_RAM_BLOCK];
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount;
    cnor_fs_vfs_mount_t *slots[1];
    mount.owner = lh_null;
    if (!cnor_fs_ramdisk_init(&disk, cnor_qemu_module_blob, media_size, CNOR_QEMU_MODULE_RAM_BLOCK,
                              lh_bool_false) ||
        !cnor_fs_extent_init(&volume, &disk.block, entries, sizeof(entries) / sizeof(entries[0]),
                             sector, sizeof(sector)) ||
        !cnor_fs_vfs_init(&vfs, slots, 1) || !cnor_fs_vfs_mount(&vfs, &mount, "module", &volume.fs))
    {
        return lh_bool_false;
    }
    lh_bool_t ok = visitor(context, &vfs);
    return cnor_fs_vfs_unmount(&mount) && ok;
}

lh_bool_t
cnor_qemu_module_ram_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space,
                           const cnor_qemu_module_hardware_t *hardware)
{
    return cnor_qemu_module_probe(boot, space, mount_source, "/module/runtime.cnm",
                                  "/module/provider.cnm", hardware);
}
