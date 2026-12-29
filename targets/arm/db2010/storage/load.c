/**
 * @file
 * @brief Native ELF file proof through the actual DB2010 card FIFO and FAT32.
 */
#include "targets/qemu/program/storage/load.h"
#include "adapters/hardware/db2010/mstick/mstick.h"
#include "adapters/hardware/db2010/mstick/register.h"
#include "adapters/storage/mbr/mbr.h"
#include "adapters/storage/mbr/format.h"
#include "adapters/storage/fat32/fat32.h"
#include "adapters/storage/mstick/format.h"
#include "cnor/device/binding.h"
#include "cnor/service.h"
#include "cnor/process/load/file.h"
#include "targets/qemu/arm/semihost.h"

/**
 * @brief Maximum independently linked executable length.
 */
#ifndef CNOR_DB2010_CARD_ELF_BYTES
#    define CNOR_DB2010_CARD_ELF_BYTES 131072u
#endif
/**
 * @brief Independent ELF loader buffer, never part of card backing storage.
 */
static uint8_t executable[CNOR_DB2010_CARD_ELF_BYTES];
/**
 * @brief Sector scratch for partition and filesystem metadata reads.
 */
static uint8_t sector[CNOR_MSTICK_SECTOR];

/**
 * @brief Read the independently prepared primary partition via the block capability.
 * @param[in] block Live borrowed card block provider.
 * @param[in,out] pages Empty target process page set.
 * @param[in] bytes Independently linked ELF reference bytes.
 * @param[in] size File length.
 * @param[in] config Trusted loader configuration.
 * @param[out] image Output prepared process image.
 * @return true on exact checked FAT32 load and complete mount teardown.
 */
static bool
load_file(const cnor_block_t *block, cnor_process_pages_t *pages, const uint8_t *bytes, size_t size,
          const cnor_process_load_config_t *config, cnor_process_image_t *image)
{
    cnor_mbr_partition_t partition;
    cnor_fat32_t volume;
    cnor_fat32_slot_t slot;
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount;
    cnor_vfs_mount_t *mounts[1];
    cnor_vfs_file_t file;
    mount.owner = NULL;
    file.mount = NULL;
    if (!block || block->write || !cnor_mbr_read(block, 0, &partition, sector, sizeof(sector)) ||
        (partition.type != CNOR_MBR_FAT32 && partition.type != CNOR_MBR_FAT32_LBA))
    {
        cnor_arm_semihost_write("CNOR DB2010: Memory Stick MBR rejected\n");
        return false;
    }
    if (!cnor_fat32_init(&volume, block, partition.base, partition.length, &slot, 1, sector,
                         sizeof(sector)) ||
        !cnor_vfs_init(&vfs, mounts, 1) || !cnor_vfs_mount(&vfs, &mount, "card", &volume.fs))
    {
        return false;
    }
    bool opened = cnor_vfs_open(&vfs, "/card/long program folder/user process payload.elf",
                                CNOR_FS_READ, &file);
    uint64_t file_size;
    bool ok =
        opened && cnor_vfs_size(&file, &file_size) && file_size == size &&
        cnor_process_load_elf_file(pages, &file, executable, sizeof(executable), config, image);
    for (size_t i = 0; ok && i < size; ++i)
    {
        ok = executable[i] == bytes[i];
    }
    if (opened)
    {
        ok = cnor_vfs_close(&file) && ok;
    }
    return cnor_vfs_unmount(&mount) && ok;
}

bool
cnor_qemu_program_storage_load(cnor_process_pages_t *pages, const uint8_t *bytes, size_t size,
                               const cnor_process_load_config_t *config,
                               cnor_process_image_t *image)
{
    const char *compatible[] = {"cnor,db2010-w810-mstick"};
    cnor_resource_t resources[] = {
        {"registers",
         CNOR_RESOURCE_MMIO,
         {.range = {CNOR_DB2010_MSTICK_BASE, CNOR_DB2010_MSTICK_EXTENT}}},
        {"gpio",
         CNOR_RESOURCE_MMIO,
         {.range = {CNOR_DB2010_MSTICK_GPIO_BASE, CNOR_DB2010_MSTICK_GPIO_EXTENT}}}};
    cnor_device_t device = {1, compatible, 1, resources, sizeof(resources) / sizeof(resources[0])};
    const cnor_driver_t *drivers[] = {&cnor_db2010_mstick_driver};
    cnor_device_binding_t binding = {0};
    cnor_db2010_mstick_t host;
    host.active = false;
    if (!bytes || !size || size > sizeof(executable))
    {
        return false;
    }
    if (cnor_device_bind(&binding, &device, drivers, 1, &host) != CNOR_BINDING_OK)
    {
        cnor_arm_semihost_write("CNOR DB2010: Memory Stick bind failed\n");
        return false;
    }
    cnor_service_registry_t registry;
    const cnor_service_t *services[1];
    cnor_service_capability_t capability = {CNOR_BLOCK_CONTRACT, CNOR_BLOCK_VERSION,
                                            &host.card.block};
    cnor_service_t card = {1, 0, NULL, 0, &capability, 1};
    cnor_service_lease_t lease = {0};
    bool published = cnor_service_init(&registry, services, 1) &&
                     cnor_service_publish(&registry, &card) == CNOR_SERVICE_OK;
    bool acquired =
        published && cnor_service_acquire(&registry, card.id, CNOR_BLOCK_CONTRACT,
                                          CNOR_BLOCK_VERSION, &lease) == CNOR_SERVICE_OK;
    bool ok =
        acquired && load_file(cnor_service_interface(&lease), pages, bytes, size, config, image);
    if (acquired)
    {
        ok = cnor_service_withdraw(&registry, card.id) == CNOR_SERVICE_BUSY && ok;
        ok = cnor_service_release(&lease) && ok;
    }
    if (published)
    {
        ok = cnor_service_withdraw(&registry, card.id) == CNOR_SERVICE_OK && ok;
    }
    bool removed = cnor_device_unbind(&binding) == CNOR_BINDING_OK;
    return ok && removed;
}
