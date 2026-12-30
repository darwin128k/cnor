/**
 * @file
 * @brief Shared flat frame initialization, ELF loading and frame-reuse proof.
 */
#include "targets/qemu/program/image.h"
#include "targets/qemu/program/layout.h"
#include "cnor/process/load.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#if defined(CNOR_QEMU_USE_FAT16) || defined(CNOR_QEMU_USE_FAT32)
#    include "targets/qemu/program/storage/fatload.h"
#elif defined(CNOR_QEMU_USE_VFS)
#    include "targets/qemu/program/storage/load.h"

#endif /* defined(CNOR_QEMU_USE_FAT16) || defined(CNOR_QEMU_USE_FAT32) */

/**
 * @brief Complete independently linked ELF byte range.
 */
extern cnor_uint8_t cnor_qemu_program_elf[];
/**
 * @brief Exclusive end of ELF file bytes.
 */
extern cnor_uint8_t cnor_qemu_program_elf_end[];

cnor_bool_t
cnor_qemu_program_fill(void *context, cnor_uint64_t physical, cnor_size_t page_bytes,
                       cnor_size_t offset, const cnor_uint8_t *source, cnor_size_t count)
{
    (void)context;
    if (!page_bytes || physical > CNOR_UINTPTR_MAX ||
        page_bytes - 1u > CNOR_UINTPTR_MAX - physical || offset > page_bytes ||
        count > page_bytes - offset || (count && !source))
    {
        return CNOR_FALSE;
    }
    volatile cnor_uint8_t *frame = (volatile cnor_uint8_t *)(cnor_uintptr_t)physical;
    for (cnor_size_t i = 0; i < page_bytes; ++i)
    {
        frame[i] = 0;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        frame[offset + i] = source[i];
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_qemu_program_load(cnor_process_pages_t *pages, const cnor_process_image_t *native,
                       cnor_uint16_t machine, cnor_uint32_t alignment, void *context,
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
    return cnor_qemu_program_fat_load(pages, cnor_qemu_program_elf,
                                      (cnor_uintptr_t)cnor_qemu_program_elf_end -
                                          (cnor_uintptr_t)cnor_qemu_program_elf,
                                      &config, image);
#elif defined(CNOR_QEMU_USE_VFS)
    return cnor_qemu_program_storage_load(pages, cnor_qemu_program_elf,
                                          (cnor_uintptr_t)cnor_qemu_program_elf_end -
                                              (cnor_uintptr_t)cnor_qemu_program_elf,
                                          &config, image);
#else
    return cnor_process_load_elf32(pages, cnor_qemu_program_elf,
                                   (cnor_uintptr_t)cnor_qemu_program_elf_end -
                                       (cnor_uintptr_t)cnor_qemu_program_elf,
                                   &config, image);

#endif /* defined(CNOR_QEMU_USE_FAT16) || defined(CNOR_QEMU_USE_FAT32) */
}

cnor_bool_t
cnor_qemu_program_reuse(cnor_physical_t *physical, const cnor_uint64_t *expected, cnor_size_t count)
{
    cnor_uint64_t frames[CNOR_QEMU_PROGRAM_PAGES * CNOR_QEMU_PROGRAM_INSTANCES];
    if (!expected || count > sizeof(frames) / sizeof(frames[0]))
    {
        return CNOR_FALSE;
    }
    cnor_size_t allocated = 0;
    cnor_bool_t ok = CNOR_TRUE;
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
