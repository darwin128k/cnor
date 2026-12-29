/**
 * @file
 * @brief Temporary read-only extent mount of the independently compiled module file.
 */
#include "targets/qemu/module/ram.h"
#include "targets/qemu/module/probe.h"
#include "targets/qemu/module/native.h"
#include "adapters/storage/ramdisk/ramdisk.h"
#include "adapters/storage/extent/extent.h"

/**
 * @brief Native logical block size for the padded image.
 */
#ifndef CNOR_QEMU_MODULE_RAM_BLOCK
#    define CNOR_QEMU_MODULE_RAM_BLOCK 16u
#endif
/**
 * @brief Independently generated raw module file.
 */
extern uint8_t cnor_qemu_module_blob[];
/**
 * @brief Exact file end, before media padding.
 */
extern uint8_t cnor_qemu_module_blob_end[];
/**
 * @brief Aligned logical media end.
 */
extern uint8_t cnor_qemu_module_media_end[];

/**
 * @brief Visit a temporary immutable mount from the separately built file.
 * @param[in] visitor Required operation.
 * @param[in,out] context Trusted visitor state.
 * @return true after successful visit and unmount.
 */
static bool
mount_source(cnor_qemu_module_visitor_fn_t visitor, void *context)
{
    size_t size = (uintptr_t)cnor_qemu_module_blob_end - (uintptr_t)cnor_qemu_module_blob;
    size_t media_size = (uintptr_t)cnor_qemu_module_media_end - (uintptr_t)cnor_qemu_module_blob;
    cnor_ramdisk_t disk;
    cnor_extent_t volume;
    cnor_extent_entry_t entry = {"runtime.cnm", 0, size, size, false};
    uint8_t sector[CNOR_QEMU_MODULE_RAM_BLOCK];
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount;
    cnor_vfs_mount_t *slots[1];
    mount.owner = NULL;
    if (!cnor_ramdisk_init(&disk, cnor_qemu_module_blob, media_size, CNOR_QEMU_MODULE_RAM_BLOCK,
                           false) ||
        !cnor_extent_init(&volume, &disk.block, &entry, 1, sector, sizeof(sector)) ||
        !cnor_vfs_init(&vfs, slots, 1) || !cnor_vfs_mount(&vfs, &mount, "module", &volume.fs))
    {
        return false;
    }
    bool ok = visitor(context, &vfs);
    return cnor_vfs_unmount(&mount) && ok;
}

bool
cnor_qemu_module_ram_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space)
{
    cnor_qemu_module_native_t native;
    cnor_module_image_backend_t backend;
    native.arena.sealed = false;
    if (cnor_qemu_module_backend(&backend, &native, space, CNOR_MODULE_CODE_WX) ||
        !cnor_qemu_module_backend(&backend, &native, space,
                                  space ? CNOR_MODULE_CODE_READ_ONLY : CNOR_MODULE_CODE_FLAT))
    {
        return false;
    }
    bool ok = cnor_qemu_module_probe(boot, &backend, mount_source, "/module/runtime.cnm");
    return cnor_qemu_module_finish(&native) && ok;
}
