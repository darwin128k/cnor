/**
 * @file
 * @brief Shared native ELF test input preparation and reclamation verification.
 */
#ifndef CNOR_QEMU_PROGRAM_IMAGE_H
#define CNOR_QEMU_PROGRAM_IMAGE_H

#include "cnor/process/pages.h"
#include "cnor/process/image.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Maximum private frames per test process.
 */
#ifndef CNOR_QEMU_PROGRAM_PAGES
#    define CNOR_QEMU_PROGRAM_PAGES 8u
#endif /* CNOR_QEMU_PROGRAM_PAGES */

/**
 * @brief Initialize one physical frame while addressing is flat.
 * @param[in,out] context Unused flat board context.
 * @param[in] physical Owned frame base.
 * @param[in] page_bytes Physical page length.
 * @param[in] offset Initialized byte offset.
 * @param[in] source Borrowed file bytes, NULL when count is zero.
 * @param[in] count Number of bytes to copy.
 * @return true after all frame bytes are initialized.
 */
lh_bool_t
cnor_qemu_program_fill(void *context, lh_u64_t physical, lh_usize_t page_bytes, lh_usize_t offset,
                       const lh_u8_t *source, lh_usize_t count);

/**
 * @brief Load the separately linked ELF into a board-owned root.
 * @param[in,out] pages Empty initialized ownership set.
 * @param[in] native Board-prepared native storage.
 * @param[in] machine Target ELF machine.
 * @param[in] alignment Entry alignment in bytes.
 * @param[in,out] context Trusted syscall and reclamation state.
 * @param[out] image Output loaded process descriptor.
 * @return true on successful load.
 */
lh_bool_t
cnor_qemu_program_load(cnor_process_pages_t *pages, const cnor_process_image_t *native,
                       lh_u16_t machine, lh_u32_t alignment, void *context,
                       cnor_process_image_t *image);

/**
 * @brief Verify saved physical pages are available again in allocation order.
 * @param[in,out] physical Initialized allocator.
 * @param[in] expected Previously owned physical pages in allocation order.
 * @param[in] count Number of expected records, at most twice CNOR_QEMU_PROGRAM_PAGES.
 * @return true when each frame is reacquired and released.
 */
lh_bool_t
cnor_qemu_program_reuse(cnor_physical_t *physical, const lh_u64_t *expected, lh_usize_t count);

#endif /* CNOR_QEMU_PROGRAM_IMAGE_H */
