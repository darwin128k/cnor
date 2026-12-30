/**
 * @file
 * @brief Native module container validation, independent of executable memory.
 */
#ifndef CNOR_MODULE_IMAGE_PARSE_H
#define CNOR_MODULE_IMAGE_PARSE_H

#include "cnor/module/image/view.h"
#include "cnor/module/runtime/bindings.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Read an encoded dependency identifier from a validated view.
 * @param[in] view Live validated image view.
 * @param[in] index In-range dependency index.
 * @return Decoded identifier or zero on invalid index.
 */
cnor_uint32_t
cnor_module_image_requirement(const cnor_module_image_view_t *view, cnor_size_t index);

/**
 * @brief Validate exact length, version, machine, callback offsets and dependencies.
 * @param[in] bytes Borrowed readable image bytes.
 * @param[in] size Accessible image size in bytes.
 * @param[in] machine Required native machine identity, nonzero.
 * @param[in] alignment Required power-of-two callback alignment in bytes.
 * @param[out] view Output borrowed view, unchanged on failure.
 * @return true for a supported structurally valid image.
 */
cnor_bool_t
cnor_module_image_parse(const cnor_uint8_t *bytes, cnor_size_t size, cnor_uint32_t machine,
                        cnor_uint32_t alignment, cnor_module_image_view_t *view);
/**
 * @brief Match encoded module declarations against a trusted native binding plan.
 * The file contains identities and versions only, never native interface pointers.
 * @param[in] view Validated image view.
 * @param[in] bindings Trusted plan with stable arrays, or null for version one.
 * @return true when counts, order, provider, names and versions match exactly.
 */
cnor_bool_t
cnor_module_image_matches(const cnor_module_image_view_t *view,
                          const cnor_module_bindings_t *bindings);

#endif /* CNOR_MODULE_IMAGE_PARSE_H */
