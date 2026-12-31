/**
 * @file
 * @brief Native card lifetime and temporary FAT32 mount shared by file consumers.
 */
#include "targets/arm/db2010/storage/mount.h"
#include "adapters/hardware/db2010/mstick/mstick.h"
#include "adapters/hardware/db2010/mstick/register.h"
#include "cnor/fs/mbr.h"
#include "cnor/fs/mbr/format.h"
#include "cnor/fs/fat32.h"
#include "cnor/fs/mstick/format.h"
#include "cnor/dev/binding.h"
#include "cnor/service.h"
#include "targets/qemu/arm/semihost.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Serialized sector scratch for the temporary mount.
 */
static lh_u8_t sector[CNOR_FS_MSTICK_SECTOR];

/**
 * @brief Compose a temporary FAT32 mount over the verified block service.
 * @param[in] block Live block provider.
 * @param[in] visit Required synchronous mount visitor.
 * @param[in,out] context Trusted visitor context.
 * @return true after successful operation and unmount.
 */
static lh_bool_t
mount_card(const cnor_fs_block_t *block, cnor_db2010_card_visit_fn_t visit, void *context)
{
    cnor_fs_mbr_partition_t partition;
    cnor_fs_fat32_t volume;
    cnor_fs_fat32_slot_t slot;
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount;
    cnor_fs_vfs_mount_t *mounts[1];
    mount.owner = lh_null;
    if (!block || block->write || !cnor_fs_mbr_read(block, 0, &partition, sector, sizeof(sector)) ||
        (partition.type != CNOR_FS_MBR_FAT32 && partition.type != CNOR_FS_MBR_FAT32_LBA))
    {
        cnor_arm_semihost_write("CNOR DB2010: Memory Stick MBR rejected\n");
        return lh_bool_false;
    }
    if (!cnor_fs_fat32_init(&volume, block, partition.base, partition.length, &slot, 1, sector,
                            sizeof(sector)) ||
        !cnor_fs_vfs_init(&vfs, mounts, 1) || !cnor_fs_vfs_mount(&vfs, &mount, "card", &volume.fs))
    {
        return lh_bool_false;
    }
    lh_bool_t ok = visit(context, &vfs);
    return cnor_fs_vfs_unmount(&mount) && ok;
}

lh_bool_t
cnor_db2010_card_visit(cnor_db2010_card_visit_fn_t visit, void *context)
{
    const char *compatible[] = {"cnor,db2010-w810-mstick"};
    cnor_dev_resource_t resources[] = {
        {"registers",
         CNOR_DEV_RESOURCE_MMIO,
         {.range = {CNOR_DB2010_MSTICK_BASE, CNOR_DB2010_MSTICK_EXTENT}}},
        {"gpio",
         CNOR_DEV_RESOURCE_MMIO,
         {.range = {CNOR_DB2010_MSTICK_GPIO_BASE, CNOR_DB2010_MSTICK_GPIO_EXTENT}}}};
    cnor_dev_t device = {1, compatible, 1, resources, sizeof(resources) / sizeof(resources[0])};
    const cnor_dev_driver_t *drivers[] = {&cnor_db2010_mstick_driver};
    cnor_dev_binding_t binding = {0};
    cnor_db2010_mstick_t host;
    host.active = lh_bool_false;
    if (!visit)
    {
        return lh_bool_false;
    }
    if (cnor_dev_bind(&binding, &device, drivers, 1, &host) != CNOR_DEV_BINDING_OK)
    {
        cnor_arm_semihost_write("CNOR DB2010: Memory Stick bind failed\n");
        return lh_bool_false;
    }
    cnor_service_registry_t registry;
    const cnor_service_t *services[1];
    cnor_service_capability_t capability = {CNOR_FS_BLOCK_CONTRACT, CNOR_FS_BLOCK_VERSION,
                                            &host.card.block};
    cnor_service_t card = {1, 0, lh_null, 0, &capability, 1};
    cnor_service_lease_t lease = {0};
    lh_bool_t published = cnor_service_init(&registry, services, 1) &&
                          cnor_service_publish(&registry, &card) == CNOR_SERVICE_OK;
    lh_bool_t acquired =
        published && cnor_service_acquire(&registry, card.id, CNOR_FS_BLOCK_CONTRACT,
                                          CNOR_FS_BLOCK_VERSION, &lease) == CNOR_SERVICE_OK;
    lh_bool_t ok = acquired && mount_card(cnor_service_interface(&lease), visit, context);
    if (acquired)
    {
        ok = cnor_service_withdraw(&registry, card.id) == CNOR_SERVICE_BUSY && ok;
        ok = cnor_service_release(&lease) && ok;
    }
    if (published)
    {
        ok = cnor_service_withdraw(&registry, card.id) == CNOR_SERVICE_OK && ok;
    }
    lh_bool_t removed = cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK;
    return ok && removed;
}
