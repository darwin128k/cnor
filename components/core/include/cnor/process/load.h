/**
 * @file
 * @brief Optional static ELF32 process image loader.
 */
#ifndef CNOR_PROCESS_LOAD_H
#define CNOR_PROCESS_LOAD_H

#include "cnor/process/load/config.h"
#include "cnor/process/pages.h"
#include "cnor/process/image.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Load a bounded static ELF32 image and separate guarded stack.
 * @param[in,out] pages Initialized empty ownership set, target space inactive.
 * @param[in] bytes Borrowed immutable executable byte range.
 * @param[in] size File length in bytes.
 * @param[in] config Trusted virtual-range, stack and native context policy.
 * @param[out] image Writable prepared descriptor, unchanged on failure.
 * @return true for fully initialized mappings and a valid entry.
 *
 * All loadable pages must be disjoint, page-congruent and inside the user range.
 * Existing mappings cannot be replaced. On failure roll back all private
 * pages; if rollback itself fails, the retained ownership set must be retried.
 * On success the file buffer need not remain live. Code is read-only and
 * mutable segments writable; NX is not available on the current legacy MMUs.
 */
cnor_bool_t
cnor_process_load_elf32(cnor_process_pages_t *pages, const cnor_uint8_t *bytes, cnor_size_t size,
                        const cnor_process_load_config_t *config, cnor_process_image_t *image);

#endif /* CNOR_PROCESS_LOAD_H */
