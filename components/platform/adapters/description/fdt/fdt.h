/**
 * @file
 * @brief Bounded read-only flattened Devicetree parser.
 */
#ifndef CNOR_FDT_H
#define CNOR_FDT_H

#include "adapters/description/fdt/view.h"
#include "adapters/description/fdt/property.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Validate a version-17 blob, reservations and complete token hierarchy.
 * @param[out] view Writable result, unchanged on failure.
 * @param[in] bytes Readable blob bytes, potentially unaligned.
 * @param[in] size Accessible extent in bytes.
 * @return true for the supported well-formed subset.
 */
lh_bool_t
cnor_fdt_open(cnor_fdt_t *view, const void *bytes, lh_usize_t size);

/**
 * @brief Locate a direct child by exact node name, including unit address.
 * @param[in] view Previously validated immutable view.
 * @param[in] parent Root or previously returned node token offset.
 * @param[in] name Nonempty terminated node name.
 * @return Child token offset, or SIZE_MAX when absent or ambiguous.
 */
lh_usize_t
cnor_fdt_child(const cnor_fdt_t *view, lh_usize_t parent, const char *name);

/**
 * @brief Find one directly owned property, without searching descendants.
 * @param[in] view Previously validated immutable view.
 * @param[in] node Root or previously returned node offset.
 * @param[in] name Nonempty terminated property name.
 * @param[out] property Writable borrowed view, unchanged unless found uniquely.
 * @return Found, absent or invalid outcome.
 */
cnor_fdt_result_t
cnor_fdt_property(const cnor_fdt_t *view, lh_usize_t node, const char *name,
                  cnor_fdt_property_t *property);

/**
 * @brief Decode one big-endian 32-bit property cell.
 * @param[in] property Bounded cell array.
 * @param[in] index Zero-based cell index.
 * @param[out] cell Writable result, unchanged on failure.
 * @return true for an in-range cell in a cell-aligned property.
 */
lh_bool_t
cnor_fdt_cell(const cnor_fdt_property_t *property, lh_usize_t index, lh_u32_t *cell);

/**
 * @brief Decode a complete nonempty NUL-terminated string list.
 * @param[in] property Bounded string-list property.
 * @param[out] strings Writable array of borrowed string pointers.
 * @param[in] capacity Number of available pointer slots.
 * @param[out] count Number of decoded strings, unchanged on failure.
 * @return true if all strings are nonempty, terminated and fit the output.
 * On failure the output pointer array may contain a partial result.
 */
lh_bool_t
cnor_fdt_strings(const cnor_fdt_property_t *property, const char **strings, lh_usize_t capacity,
                 lh_usize_t *count);

#endif /* CNOR_FDT_H */
