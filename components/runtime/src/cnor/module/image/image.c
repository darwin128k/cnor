/**
 * @file
 * @brief Trusted native module staging, lifecycle composition and retryable release.
 */
#include "cnor/module/image.h"
#include "cnor/module/image/parse.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Release the staged image without invalidating retry state on failure.
 * @param[in,out] image Prepared inactive module.
 * @return Explicit release status.
 */
static cnor_status_t
release(cnor_module_image_t *image)
{
    if (!image->backend->release(image->backend->context))
    {
        return CNOR_RELEASE_FAILED;
    }
    image->prepared = lh_bool_false;
    image->self = lh_null;
    image->backend = lh_null;
    image->module.start = lh_null;
    image->module.stop = lh_null;
    return CNOR_OK;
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
    cnor_module_image_view_t view;
    if (!image || image->prepared || image->self || image->entry.owner || !runtime || !backend ||
        !backend->stage || !backend->release ||
        !cnor_module_image_parse(bytes, size, backend->machine, backend->alignment, &view) ||
        !cnor_module_image_matches(&view, bindings))
    {
        return CNOR_INVALID;
    }
    cnor_module_start_fn_t start = lh_null;
    cnor_module_stop_fn_t stop = lh_null;
    if (!backend->stage(backend->context, &view, &start, &stop))
    {
        return CNOR_LOAD_FAILED;
    }
    image->backend = backend;
    image->prepared = lh_bool_true;
    image->self = image;
    if (!start || ((view.stop == CNOR_MODULE_IMAGE_NO_STOP) != (stop == lh_null)))
    {
        return release(image) == CNOR_OK ? CNOR_LOAD_FAILED : CNOR_RELEASE_FAILED;
    }
    for (lh_usize_t i = 0; i < view.requires_count; ++i)
    {
        image->
            requires[
                    i] = cnor_module_image_requirement(&view, i);
    }
    image->module.version = CNOR_MODULE_VERSION;
    image->module.id = view.id;
    image->module.
        requires
    = image->
          requires;
    image->module.requires_count = view.requires_count;
    image->module.start = start;
    image->module.stop = stop;
    image->module.context = context;
    cnor_status_t status =
        cnor_module_runtime_start_bound(runtime, &image->entry, &image->module, bindings);
    if (status != CNOR_OK && release(image) != CNOR_OK)
    {
        return CNOR_RELEASE_FAILED;
    }
    return status;
}

cnor_status_t
cnor_module_image_unload(cnor_module_image_t *image)
{
    if (!image || !image->prepared || image->self != image || !image->backend)
    {
        return CNOR_INVALID;
    }
    if (image->entry.owner)
    {
        cnor_status_t status = cnor_module_runtime_stop(&image->entry);
        if (status != CNOR_OK)
        {
            return status;
        }
    }
    return release(image);
}
