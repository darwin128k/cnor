/**
 * @file
 * @brief Temporary read-only extent mount of the independently compiled module file.
 */
#include "targets/qemu/module/ram.h"
#include "targets/qemu/module/probe.h"
#include "adapters/storage/ramdisk/ramdisk.h"
#include "adapters/storage/extent/extent.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief Native logical block size for the padded image.
 */
#ifndef CNOR_QEMU_MODULE_RAM_BLOCK
#    define CNOR_QEMU_MODULE_RAM_BLOCK 16u

#endif /* CNOR_QEMU_MODULE_RAM_BLOCK */
/**
 * @brief Independently generated raw module file.
 */
extern lh_uint8_t cnor_qemu_module_blob[];
/**
 * @brief Exact file end, before media padding.
 */
extern lh_uint8_t cnor_qemu_module_blob_end[];
/**
 * @brief Aligned logical media end.
 */
extern lh_uint8_t cnor_qemu_module_media_end[];

#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
/**
 * @brief Independently generated provider file.
 */
extern lh_uint8_t cnor_qemu_provider_blob[];
/**
 * @brief Exact provider file end, before media padding.
 */
extern lh_uint8_t cnor_qemu_provider_blob_end[];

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
    lh_size_t size = (lh_uintptr_t)cnor_qemu_module_blob_end - (lh_uintptr_t)cnor_qemu_module_blob;
    lh_size_t media_size =
        (lh_uintptr_t)cnor_qemu_module_media_end - (lh_uintptr_t)cnor_qemu_module_blob;
    cnor_ramdisk_t disk;
    cnor_extent_t volume;
    cnor_extent_entry_t entries[] = {
        {"runtime.cnm", 0, size, size, LH_FALSE},
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
        {"provider.cnm",
         (lh_uintptr_t)cnor_qemu_provider_blob - (lh_uintptr_t)cnor_qemu_module_blob,
         (lh_uintptr_t)cnor_qemu_provider_blob_end - (lh_uintptr_t)cnor_qemu_provider_blob,
         (lh_uintptr_t)cnor_qemu_provider_blob_end - (lh_uintptr_t)cnor_qemu_provider_blob,
         LH_FALSE},

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    };
    lh_uint8_t sector[CNOR_QEMU_MODULE_RAM_BLOCK];
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount;
    cnor_vfs_mount_t *slots[1];
    mount.owner = LH_NULL;
    if (!cnor_ramdisk_init(&disk, cnor_qemu_module_blob, media_size, CNOR_QEMU_MODULE_RAM_BLOCK,
                           LH_FALSE) ||
        !cnor_extent_init(&volume, &disk.block, entries, sizeof(entries) / sizeof(entries[0]),
                          sector, sizeof(sector)) ||
        !cnor_vfs_init(&vfs, slots, 1) || !cnor_vfs_mount(&vfs, &mount, "module", &volume.fs))
    {
        return LH_FALSE;
    }
    lh_bool_t ok = visitor(context, &vfs);
    return cnor_vfs_unmount(&mount) && ok;
}

lh_bool_t
cnor_qemu_module_ram_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space)
{
    return cnor_qemu_module_probe(boot, space, mount_source, "/module/runtime.cnm",
                                  "/module/provider.cnm");
}
