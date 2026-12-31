/**
 * @file
 * @brief Load program files into a slot and copy checked bytes of its program.
 */
#include "targets/qemu/program/slot.h"
#include "cnor/fs/vfs.h"
#include "cnor/sys/process/load/file.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Largest executable in bytes.
 */
#ifndef CNOR_QEMU_PROGRAM_SLOT_BYTES
#    define CNOR_QEMU_PROGRAM_SLOT_BYTES 131072u
#endif /* CNOR_QEMU_PROGRAM_SLOT_BYTES */

/**
 * @brief Executable read buffer, used by one start at a time.
 */
static lh_u8_t executable[CNOR_QEMU_PROGRAM_SLOT_BYTES];

/**
 * @brief Read checked user bytes of the running program.
 * @param[in,out] context Program slot.
 * @param[in] address Checked user address.
 * @param[out] data Kernel destination.
 * @param[in] size Checked byte count.
 * @return true only in the address space of this program.
 */
static lh_bool_t
read_user(void *context, lh_u32_t address, lh_u8_t *data, lh_usize_t size)
{
    const cnor_qemu_program_slot_t *slot = context;
    if (slot->cpu->active != slot->image->native)
    {
        return lh_bool_false;
    }
    const volatile lh_u8_t *source = (const volatile lh_u8_t *)(lh_uaddr_t)address;
    for (lh_usize_t i = 0; i < size; ++i)
    {
        data[i] = source[i];
    }
    return lh_bool_true;
}

/**
 * @brief Write checked user bytes of the running program.
 * @param[in,out] context Program slot.
 * @param[in] address Checked writable user address.
 * @param[in] data Kernel source.
 * @param[in] size Checked byte count.
 * @return true only in the address space of this program.
 */
static lh_bool_t
write_user(void *context, lh_u32_t address, const lh_u8_t *data, lh_usize_t size)
{
    const cnor_qemu_program_slot_t *slot = context;
    if (slot->cpu->active != slot->image->native)
    {
        return lh_bool_false;
    }
    volatile lh_u8_t *target = (volatile lh_u8_t *)(lh_uaddr_t)address;
    for (lh_usize_t i = 0; i < size; ++i)
    {
        target[i] = data[i];
    }
    return lh_bool_true;
}

lh_bool_t
cnor_qemu_program_slot_init(cnor_qemu_program_slot_t *slot, cnor_physical_t *physical,
                            const cnor_process_image_t *image, const cnor_space_t *cpu)
{
    slot->image = image;
    slot->cpu = cpu;
    slot->access.pages = &slot->pages;
    slot->access.read = read_user;
    slot->access.write = write_user;
    slot->access.context = slot;
    return cnor_process_pages_init(&slot->pages, physical, image->space, slot->records,
                                   CNOR_QEMU_PROGRAM_PAGES, cnor_qemu_program_fill, lh_null);
}

/**
 * @brief Load a program file into the pages of a slot.
 * @param[in,out] slot Free slot without pages.
 * @param[in,out] host Initialized shared mechanisms.
 * @param[in] path Trusted absolute path.
 * @param[in,out] context Borrowed state for the system calls.
 * @param[out] image Prepared process image.
 * @return true on success; otherwise the caller releases the pages.
 */
static lh_bool_t
load(cnor_qemu_program_slot_t *slot, cnor_qemu_program_host_t *host, const char *path,
     void *context, cnor_process_image_t *image)
{
    cnor_process_load_config_t config = {
        host->native->machine,      host->native->alignment,   CNOR_QEMU_PROGRAM_CODE,
        CNOR_QEMU_PROGRAM_USER_END, CNOR_QEMU_PROGRAM_STACK,   CNOR_QEMU_PROGRAM_PAGE,
        slot->image->native,        slot->image->continuation, context};
    cnor_fs_vfs_file_t file;
    file.mount = lh_null;
    if (!cnor_fs_vfs_open(&host->vfs, path, CNOR_FS_READ, &file))
    {
        return lh_bool_false;
    }
    lh_bool_t ok = cnor_sys_process_load_elf_file(&slot->pages, &file, executable,
                                                  sizeof(executable), &config, image);
    return cnor_fs_vfs_close(&file) && ok;
}

cnor_process_instance_t *
cnor_qemu_program_slot_start(cnor_qemu_program_slot_t *slot, cnor_qemu_program_host_t *host,
                             const char *path, void *context)
{
    cnor_process_image_t image;
    cnor_process_instance_config_t config = {
        &host->cpu, &host->calls, host->native->enter, host->ticks, lh_null, context, host->detach};
    /* A failed release of an earlier attempt is retried here. */
    if (slot->pages.count && !cnor_process_pages_release(&slot->pages))
    {
        return lh_null;
    }
    if (!load(slot, host, path, context, &image) ||
        !cnor_process_instance_init(&slot->instance, &slot->pages, &image, &config) ||
        !cnor_process_instance_register(&slot->instance, &host->scheduler))
    {
        (void)cnor_process_pages_release(&slot->pages);
        return lh_null;
    }
    return &slot->instance;
}
