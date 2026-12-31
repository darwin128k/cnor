/**
 * @file
 * @brief Validated Memory Stick PRO attribute geometry parsing.
 */
#ifndef CNOR_FS_MSTICK_ATTRIBUTES_H
#define CNOR_FS_MSTICK_ATTRIBUTES_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Find the unique bounded system information attribute.
 * @param[in] sector First readable 512-byte attribute sector.
 * @param[out] offset Byte offset of the system information prefix.
 * @return true when the table and system information range are valid.
 */
lh_bool_t
cnor_fs_mstick_system_offset(const lh_u8_t *sector, lh_u32_t *offset);

/**
 * @brief Decode the advertised user capacity for supported 512-byte units.
 * @param[in] info Readable system information prefix of at least 46 bytes.
 * @param[out] sectors Logical user-data sector count.
 * @return true for nonempty consistent geometry.
 */
lh_bool_t
cnor_fs_mstick_system_capacity(const lh_u8_t *info, lh_u32_t *sectors);

#endif /* CNOR_FS_MSTICK_ATTRIBUTES_H */
