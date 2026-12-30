/**
 * @file
 * @brief Architecture-specific trusted native module staging boundary.
 */
#ifndef CNOR_MODULE_IMAGE_BACKEND_H
#define CNOR_MODULE_IMAGE_BACKEND_H

#include "cnor/module/descriptor.h"
#include "cnor/module/image/view.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Stage code and produce the typed callbacks for a validated image.
 * Copy the complete payload into independent executable storage and synchronize
 * instruction access, and enforce the platform execution-memory policy.
 * Image bytes and staged storage must not alias. A failing callback must release any partial allocation.
 * @param[in,out] context Caller-owned backend state.
 * @param[in] view Checked image and callback offsets, borrowed for this call only.
 * @param[out] start Required native lifecycle callback.
 * @param[out] stop Native stop callback, null for the absent-stop marker.
 * @return true when code is staged and executable.
 */
typedef cnor_bool_t (*cnor_module_image_stage_fn_t)(void *context,
                                                    const cnor_module_image_view_t *view,
                                                    cnor_module_start_fn_t *start,
                                                    cnor_module_stop_fn_t *stop);

/**
 * @brief Release staged executable storage after all lifecycle calls have stopped.
 * @param[in,out] context Backend state owning the staged image.
 * @return true on release; false preserves the ownership for retry.
 */
typedef cnor_bool_t (*cnor_module_image_release_fn_t)(void *context);

/**
 * @brief Stable exclusive backend descriptor for one trusted native image.
 */
struct cnor_module_image_backend
{
    /**
     * @brief Required machine identifier.
     */
    cnor_uint32_t machine;
    /**
     * @brief Power-of-two native callback alignment in bytes.
     */
    cnor_uint32_t alignment;
    /**
     * @brief Required staging callback.
     */
    cnor_module_image_stage_fn_t stage;
    /**
     * @brief Required retry-safe release callback.
     */
    cnor_module_image_release_fn_t release;
    /**
     * @brief Borrowed per-image state, kept alive until release.
     */
    void *context;
};
/**
 * @brief Alias for a trusted native image backend.
 */
typedef struct cnor_module_image_backend cnor_module_image_backend_t;

#endif /* CNOR_MODULE_IMAGE_BACKEND_H */
