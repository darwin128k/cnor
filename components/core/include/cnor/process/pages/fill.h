/**
 * @file
 * @brief Native physical frame initialization operation.
 */
#ifndef CNOR_PROCESS_PAGES_FILL_H
#define CNOR_PROCESS_PAGES_FILL_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Zero an entire owned physical frame, then copy bounded initialized bytes.
 * @param[in,out] context Borrowed platform-specific frame access state.
 * @param[in] physical Owned physical page base.
 * @param[in] page_bytes Physical page length.
 * @param[in] offset Destination byte offset within frame.
 * @param[in] source Borrowed initialized bytes, NULL only when count is zero.
 * @param[in] count Number of initialized bytes.
 * @return true only when the full frame was initialized.
 *
 * The portable mechanism never casts physical addresses to host pointers.
 * The native backend must make the frame inaccessible to user code until
 * initialization completes; no old page contents may remain visible.
 */
typedef lh_bool_t (*cnor_process_fill_fn_t)(void *context, lh_uint64_t physical,
                                            lh_size_t page_bytes, lh_size_t offset,
                                            const lh_uint8_t *source, lh_size_t count);

#endif /* CNOR_PROCESS_PAGES_FILL_H */
