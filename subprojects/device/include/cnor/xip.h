/**
 * @file
 * @brief Independent execute-in-place address validation contract.
 */
#ifndef CNOR_XIP_H
#define CNOR_XIP_H

#include "cnor/xip/state.h"
#include "cnor/types/boolean.h"

/**
 * @brief Resolve a nonempty executable extent within a trusted stable mapping.
 * The provider has already made the range read-only and executable.
 * The caller remains responsible for trust, instruction-set compatibility, ABI,
 * entry offsets, and invoking the resulting numeric address through its architecture.
 * This function neither executes nor copies bytes and performs no permission changes.
 * @param[in] mapping Borrowed immutable mapping descriptor.
 * @param[in] offset Byte offset within the mapping.
 * @param[in] size Nonzero number of bytes occupied by the code extent.
 * @param[out] address Resolved aligned native address, unchanged on failure.
 * @return true only if the mapping and entire requested aligned extent are valid.
 */
cnor_bool_t
cnor_xip_locate(const cnor_xip_t *mapping, cnor_size_t offset, cnor_size_t size,
                cnor_uintptr_t *address);

#endif /* CNOR_XIP_H */
