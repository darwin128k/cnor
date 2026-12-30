/**
 * @file
 * @brief Optional native process storage reclamation boundary.
 */
#ifndef CNOR_PROCESS_INSTANCE_RECLAIM_H
#define CNOR_PROCESS_INSTANCE_RECLAIM_H

#include "cnor/process/image.h"
#include "cnor/types/boolean.h"

/**
 * @brief Return exclusive native root and continuation storage after page release.
 * @param[in,out] context Borrowed native resource owner.
 * @param[in] image Prepared image, now inactive and with private mappings removed.
 * @return true after successful reclamation, false when retry is required.
 *
 * A failed operation must be safe to retry. Once successful it will not be
 * called again for this process instance.
 */
typedef cnor_bool_t (*cnor_process_reclaim_fn_t)(void *context, const cnor_process_image_t *image);

#endif /* CNOR_PROCESS_INSTANCE_RECLAIM_H */
