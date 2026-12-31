/**
 * @file
 * @brief Synchronous display transport callback.
 */
#ifndef CNOR_DEV_DISPLAY_PRESENT_H
#define CNOR_DEV_DISPLAY_PRESENT_H

#include "cnor/dev/display/image.h"
#include "cnor/dev/display/region.h"
#include "lh/core/bool.h"

/**
 * @brief Transfer validated source rows to the destination rectangle.
 * The provider may copy, write registers or complete a DMA transfer.
 * It must finish reading source bytes before returning, even on failure.
 * @param[in,out] context Provider-owned state; may be null if unused.
 * @param[in] region Validated destination coordinates.
 * @param[in] image Validated readable source; only row pixel bytes may be read.
 * @return true on successful transfer, false on device failure.
 * A failed transfer may have partially changed the display.
 */
typedef lh_bool_t (*cnor_dev_display_present_fn_t)(void *context,
                                                   const cnor_dev_display_region_t *region,
                                                   const cnor_dev_display_image_t *image);

#endif /* CNOR_DEV_DISPLAY_PRESENT_H */
