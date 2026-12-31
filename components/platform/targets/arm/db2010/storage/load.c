/**
 * @file
 * @brief Native ELF file proof through the shared temporary card mount.
 */
#include "targets/qemu/program/storage/load.h"
#include "targets/arm/db2010/storage/mount.h"
#include "cnor/process/load/file.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Maximum independently linked executable length.
 */
#ifndef CNOR_DB2010_CARD_ELF_BYTES
#    define CNOR_DB2010_CARD_ELF_BYTES 131072u

#endif /* CNOR_DB2010_CARD_ELF_BYTES */
/**
 * @brief Independent ELF loader buffer, never part of card backing storage.
 */
static cnor_uint8_t executable[CNOR_DB2010_CARD_ELF_BYTES];

/**
 * @brief Trusted parameters borrowed for one card ELF load.
 */
struct cnor_db2010_elf_request
{
    /**
     * @brief Target process page set.
     */
    cnor_process_pages_t *pages;
    /**
     * @brief Independently linked ELF reference.
     */
    const cnor_uint8_t *bytes;
    /**
     * @brief Original file length in bytes.
     */
    cnor_size_t size;
    /**
     * @brief Trusted loader configuration.
     */
    const cnor_process_load_config_t *config;
    /**
     * @brief Prepared process image result.
     */
    cnor_process_image_t *image;
};
/**
 * @brief Alias for one synchronous ELF load request.
 */
typedef struct cnor_db2010_elf_request cnor_db2010_elf_request_t;

/**
 * @brief Open and check the independent ELF from the live card namespace.
 * @param[in,out] context Trusted load request.
 * @param[in,out] vfs Borrowed card mount.
 * @return true after exact file load and close.
 */
static cnor_bool_t
load_file(void *context, cnor_vfs_t *vfs)
{
    cnor_db2010_elf_request_t *request = context;
    cnor_vfs_file_t file;
    file.mount = CNOR_NULL;
    cnor_bool_t opened = cnor_vfs_open(vfs, "/card/long program folder/user process payload.elf",
                                       CNOR_FS_READ, &file);
    cnor_uint64_t file_size;
    cnor_bool_t ok =
        opened && cnor_vfs_size(&file, &file_size) && file_size == request->size &&
        cnor_process_load_elf_file(request->pages, &file, executable, sizeof(executable),
                                   request->config, request->image);
    for (cnor_size_t i = 0; ok && i < request->size; ++i)
    {
        ok = executable[i] == request->bytes[i];
    }
    if (opened)
    {
        ok = cnor_vfs_close(&file) && ok;
    }
    return ok;
}

cnor_bool_t
cnor_qemu_program_storage_load(cnor_process_pages_t *pages, const cnor_uint8_t *bytes,
                               cnor_size_t size, const cnor_process_load_config_t *config,
                               cnor_process_image_t *image)
{
    if (!bytes || !size || size > sizeof(executable))
    {
        return CNOR_FALSE;
    }
    cnor_db2010_elf_request_t request = {pages, bytes, size, config, image};
    return cnor_db2010_card_visit(load_file, &request);
}
