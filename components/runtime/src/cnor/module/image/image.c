/**
 * @file
 * @brief Compose trusted native staging and module lifecycle through the independent loader.
 */
#include "cnor/module/image.h"
#include "cnor/module/image/parse.h"
#include "lh/core/loader.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Borrowed per-operation data and exact CNOR status for the LH loader backend.
 * Only the image itself retains ownership after the operation returns.
 */
struct cnor_module_image_operation
{
    /**
     * @brief Stable module image being loaded or released.
     */
    cnor_module_image_t *image;
    /**
     * @brief Runtime for activation; unused by unload.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Trusted staging backend for preparation.
     */
    const cnor_module_image_backend_t *backend;
    /**
     * @brief Borrowed module lifecycle callback state.
     */
    void *context;
    /**
     * @brief Trusted binding plan for activation.
     */
    const cnor_module_bindings_t *bindings;
    /**
     * @brief CNOR-specific failure, retained through successful rollback.
     */
    cnor_status_t status;
};

/**
 * @brief Observe actual native-image ownership and runtime activation.
 * @param[in] context Borrowed image operation.
 * @return Generic loader ownership phase.
 */
static lh_loader_state_t
image_state(const void *context)
{
    const struct cnor_module_image_operation *operation = context;
    const cnor_module_image_t *image = operation->image;
    if (!image->prepared)
    {
        return !image->self && !image->entry.owner ? lh_loader_state_empty
                                                   : lh_loader_state_invalid;
    }
    if (image->self != image || !image->backend)
    {
        return lh_loader_state_invalid;
    }
    if (image->entry.owner)
    {
        return lh_loader_state_active;
    }
    return image->module.start ? lh_loader_state_prepared : lh_loader_state_cleanup;
}

/**
 * @brief Stage an already validated image and build its stable ordinary descriptor.
 * @param[in,out] context Image operation with trusted staging peer.
 * @param[in] request Validated borrowed image view.
 * @return true on successful staging and valid callbacks; the generic loader
 * retains any staged ownership for rollback even when the callbacks are invalid.
 */
static lh_bool_t
image_prepare(void *context, const void *request)
{
    struct cnor_module_image_operation *operation = context;
    cnor_module_image_t *image = operation->image;
    const cnor_module_image_view_t *view = request;
    const cnor_module_image_backend_t *backend = operation->backend;
    cnor_module_start_fn_t start = lh_null;
    cnor_module_stop_fn_t stop = lh_null;
    if (!backend->stage(backend->context, view, &start, &stop))
    {
        operation->status = CNOR_LOAD_FAILED;
        return lh_bool_false;
    }
    image->backend = backend;
    image->prepared = lh_bool_true;
    image->self = image;
    image->module.start = lh_null;
    image->module.stop = lh_null;
    if (!start || ((view->stop == CNOR_MODULE_IMAGE_NO_STOP) != (stop == lh_null)))
    {
        operation->status = CNOR_LOAD_FAILED;
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < view->requires_count; ++i)
    {
        image->
            requires[
                    i] = cnor_module_image_requirement(view, i);
    }
    image->module.version = CNOR_MODULE_VERSION;
    image->module.id = view->id;
    image->module.
        requires
    = image->
          requires;
    image->module.requires_count = view->requires_count;
    image->module.start = start;
    image->module.stop = stop;
    image->module.context = operation->context;
    return lh_bool_true;
}

/**
 * @brief Activate the ordinary runtime entry using its exact bindings.
 * @param[in,out] context Prepared image operation.
 * @return true when the native image becomes an active module.
 */
static lh_bool_t
image_activate(void *context)
{
    struct cnor_module_image_operation *operation = context;
    cnor_module_image_t *image = operation->image;
    operation->status = cnor_module_runtime_start_bound(operation->runtime, &image->entry,
                                                        &image->module, operation->bindings);
    return operation->status == CNOR_OK;
}

/**
 * @brief Stop the module, respecting existing dependency and service leases.
 * @param[in,out] context Operation for a live image.
 * @return true when no runtime activation remains.
 */
static lh_bool_t
image_deactivate(void *context)
{
    struct cnor_module_image_operation *operation = context;
    operation->status = cnor_module_runtime_stop(&operation->image->entry);
    return operation->status == CNOR_OK;
}

/**
 * @brief Release staged native storage without invalidating retry state on failure.
 * @param[in,out] context Operation retaining the prepared inactive image.
 * @return true on release; false preserves the image and exact failure status.
 */
static lh_bool_t
image_release(void *context)
{
    struct cnor_module_image_operation *operation = context;
    cnor_module_image_t *image = operation->image;
    if (!image->backend->release(image->backend->context))
    {
        operation->status = CNOR_RELEASE_FAILED;
        return lh_bool_false;
    }
    image->prepared = lh_bool_false;
    image->self = lh_null;
    image->backend = lh_null;
    image->module.start = lh_null;
    image->module.stop = lh_null;
    return lh_bool_true;
}

/**
 * @brief Concrete CNOR image operations consumed by the generic LH model.
 */
static const lh_loader_backend_t image_model = {
    image_state, image_prepare, image_activate, image_deactivate, image_release,
};

/**
 * @brief Preserve existing CNOR-specific errors across neutral loader transitions.
 * @param[in] operation Borrowed completed operation.
 * @param[in] result Generic loader result.
 * @return Original CNOR failure, cleanup failure or successful outcome.
 */
static cnor_status_t
image_result(const struct cnor_module_image_operation *operation, lh_loader_result_t result)
{
    if (result == lh_loader_result_ok)
    {
        return CNOR_OK;
    }
    if (operation->status != CNOR_OK)
    {
        return operation->status;
    }
    return result == lh_loader_result_busy ? CNOR_BUSY : CNOR_INVALID;
}

cnor_status_t
cnor_module_image_load(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                       const lh_u8_t *bytes, lh_usize_t size,
                       const cnor_module_image_backend_t *backend, void *context)
{
    return cnor_module_image_load_bound(image, runtime, bytes, size, backend, context, lh_null);
}

cnor_status_t
cnor_module_image_load_bound(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                             const lh_u8_t *bytes, lh_usize_t size,
                             const cnor_module_image_backend_t *backend, void *context,
                             const cnor_module_bindings_t *bindings)
{
    if (image && image->busy)
    {
        return CNOR_BUSY;
    }
    cnor_module_image_view_t view;
    if (!image || image->prepared || image->self || image->entry.owner || !runtime || !backend ||
        !backend->stage || !backend->release ||
        !cnor_module_image_parse(bytes, size, backend->machine, backend->alignment, &view) ||
        !cnor_module_image_matches(&view, bindings))
    {
        return CNOR_INVALID;
    }
    struct cnor_module_image_operation operation = {image,   runtime,  backend,
                                                    context, bindings, CNOR_OK};
    lh_loader_t model;
    lh_loader_init(&model, &image_model, &operation);
    image->busy = lh_bool_true;
    const lh_loader_result_t result = lh_loader_try_load(&model, &view);
    image->busy = lh_bool_false;
    return image_result(&operation, result);
}

cnor_status_t
cnor_module_image_unload(cnor_module_image_t *image)
{
    if (image && image->busy)
    {
        return CNOR_BUSY;
    }
    if (!image || !image->prepared || image->self != image || !image->backend)
    {
        return CNOR_INVALID;
    }
    struct cnor_module_image_operation operation = {image,   lh_null, lh_null,
                                                    lh_null, lh_null, CNOR_OK};
    lh_loader_t model;
    lh_loader_init(&model, &image_model, &operation);
    image->busy = lh_bool_true;
    const lh_loader_result_t result = lh_loader_try_unload(&model);
    image->busy = lh_bool_false;
    return image_result(&operation, result);
}
