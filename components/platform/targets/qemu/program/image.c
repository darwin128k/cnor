/**
 * @file
 * @brief Shared flat frame initialization, ELF loading and frame-reuse proof.
 */
#include "targets/qemu/program/image.h"
#include "targets/qemu/program/layout.h"
#include "cnor/process/load.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/addr/limits.h"
#include "lh/core/bool.h"
#if defined(CNOR_QEMU_USE_FAT16) || defined(CNOR_QEMU_USE_FAT32)
#    include "targets/qemu/program/storage/fatload.h"
#elif defined(CNOR_QEMU_USE_VFS)
#    include "targets/qemu/program/storage/load.h"

#endif /* defined(CNOR_QEMU_USE_FAT16) || defined(CNOR_QEMU_USE_FAT32) */

/**
 * @brief Complete independently linked ELF byte range.
 */
extern lh_u8_t cnor_qemu_program_elf[];
/**
 * @brief Exclusive end of ELF file bytes.
 */
extern lh_u8_t cnor_qemu_program_elf_end[];

lh_bool_t
cnor_qemu_program_fill(void *context, lh_u64_t physical, lh_usize_t page_bytes, lh_usize_t offset,
                       const lh_u8_t *source, lh_usize_t count)
{
    (void)context;
    if (!page_bytes || physical > LH_UADDR_T_MAX || page_bytes - 1u > LH_UADDR_T_MAX - physical ||
        offset > page_bytes || count > page_bytes - offset || (count && !source))
    {
        return lh_bool_false;
    }
    volatile lh_u8_t *frame = (volatile lh_u8_t *)(lh_uaddr_t)physical;
    for (lh_usize_t i = 0; i < page_bytes; ++i)
    {
        frame[i] = 0;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        frame[offset + i] = source[i];
    }
    return lh_bool_true;
}

lh_bool_t
cnor_qemu_program_load(cnor_process_pages_t *pages, const cnor_process_image_t *native,
                       lh_u16_t machine, lh_u32_t alignment, void *context,
                       cnor_process_image_t *image)
{
    cnor_process_load_config_t config = {machine,
                                         alignment,
                                         CNOR_QEMU_PROGRAM_CODE,
                                         CNOR_QEMU_PROGRAM_USER_END,
                                         CNOR_QEMU_PROGRAM_STACK,
                                         CNOR_QEMU_PROGRAM_PAGE,
                                         native->native,
                                         native->continuation,
                                         context};
#if defined(CNOR_QEMU_USE_FAT16) || defined(CNOR_QEMU_USE_FAT32)
    return cnor_qemu_program_fat_load(
        pages, cnor_qemu_program_elf,
        (lh_uaddr_t)cnor_qemu_program_elf_end - (lh_uaddr_t)cnor_qemu_program_elf, &config, image);
#elif defined(CNOR_QEMU_USE_VFS)
    return cnor_qemu_program_storage_load(
        pages, cnor_qemu_program_elf,
        (lh_uaddr_t)cnor_qemu_program_elf_end - (lh_uaddr_t)cnor_qemu_program_elf, &config, image);
#else
    return cnor_process_load_elf32(
        pages, cnor_qemu_program_elf,
        (lh_uaddr_t)cnor_qemu_program_elf_end - (lh_uaddr_t)cnor_qemu_program_elf, &config, image);

#endif /* defined(CNOR_QEMU_USE_FAT16) || defined(CNOR_QEMU_USE_FAT32) */
}

lh_bool_t
cnor_qemu_program_reuse(cnor_physical_t *physical, const lh_u64_t *expected, lh_usize_t count)
{
    lh_u64_t frames[CNOR_QEMU_PROGRAM_PAGES * CNOR_QEMU_PROGRAM_INSTANCES];
    if (!expected || count > sizeof(frames) / sizeof(frames[0]))
    {
        return lh_bool_false;
    }
    lh_usize_t allocated = 0;
    lh_bool_t ok = lh_bool_true;
    while (allocated < count && cnor_physical_allocate(physical, &frames[allocated]))
    {
        ok = frames[allocated] == expected[allocated] && ok;
        ++allocated;
    }
    ok = allocated == count && ok;
    while (allocated)
    {
        ok = cnor_physical_release(physical, frames[--allocated]) && ok;
    }
    return ok;
}
