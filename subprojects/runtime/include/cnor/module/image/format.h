/**
 * @file
 * @brief Pointer-free native module container layout.
 */
#ifndef CNOR_MODULE_IMAGE_FORMAT_H
#define CNOR_MODULE_IMAGE_FORMAT_H
#include "cnor/types/numeric.h"
/**
 * @brief Little-endian image magic bytes CNOR.
 */
#ifndef CNOR_MODULE_IMAGE_MAGIC
#    define CNOR_MODULE_IMAGE_MAGIC 0x524f4e43u
#endif
/**
 * @brief Supported native module container format version.
 */
#ifndef CNOR_MODULE_IMAGE_FORMAT
#    define CNOR_MODULE_IMAGE_FORMAT 1u
#endif
/**
 * @brief Fixed little-endian image header length.
 */
#ifndef CNOR_MODULE_IMAGE_HEADER_BYTES
#    define CNOR_MODULE_IMAGE_HEADER_BYTES 36u
#endif
/**
 * @brief Container version field offset.
 */
#ifndef CNOR_MODULE_IMAGE_FORMAT_OFFSET
#    define CNOR_MODULE_IMAGE_FORMAT_OFFSET 4u
#endif
/**
 * @brief Required module descriptor ABI field offset.
 */
#ifndef CNOR_MODULE_IMAGE_ABI_OFFSET
#    define CNOR_MODULE_IMAGE_ABI_OFFSET 8u
#endif
/**
 * @brief ELF machine identity field offset.
 */
#ifndef CNOR_MODULE_IMAGE_MACHINE_OFFSET
#    define CNOR_MODULE_IMAGE_MACHINE_OFFSET 12u
#endif
/**
 * @brief Module identity field offset.
 */
#ifndef CNOR_MODULE_IMAGE_ID_OFFSET
#    define CNOR_MODULE_IMAGE_ID_OFFSET 16u
#endif
/**
 * @brief Dependency count field offset.
 */
#ifndef CNOR_MODULE_IMAGE_REQUIRES_OFFSET
#    define CNOR_MODULE_IMAGE_REQUIRES_OFFSET 20u
#endif
/**
 * @brief Code payload byte length field offset.
 */
#ifndef CNOR_MODULE_IMAGE_PAYLOAD_OFFSET
#    define CNOR_MODULE_IMAGE_PAYLOAD_OFFSET 24u
#endif
/**
 * @brief Start function offset in the payload.
 */
#ifndef CNOR_MODULE_IMAGE_START_OFFSET
#    define CNOR_MODULE_IMAGE_START_OFFSET 28u
#endif
/**
 * @brief Stop function offset in the payload.
 */
#ifndef CNOR_MODULE_IMAGE_STOP_OFFSET
#    define CNOR_MODULE_IMAGE_STOP_OFFSET 32u
#endif
/**
 * @brief Maximum explicit dependency identifiers per image.
 */
#ifndef CNOR_MODULE_IMAGE_MAX_REQUIRES
#    define CNOR_MODULE_IMAGE_MAX_REQUIRES 32u
#endif
/**
 * @brief Absent stop function offset sentinel.
 */
#ifndef CNOR_MODULE_IMAGE_NO_STOP
#    define CNOR_MODULE_IMAGE_NO_STOP CNOR_UINT32_MAX
#endif
/**
 * @brief Encoded byte bit count.
 */
#ifndef CNOR_MODULE_IMAGE_BYTE_SHIFT
#    define CNOR_MODULE_IMAGE_BYTE_SHIFT 8u
#endif
/**
 * @brief Container version carrying explicit versioned capability binding declarations.
 */
#ifndef CNOR_MODULE_IMAGE_BOUND_FORMAT
#    define CNOR_MODULE_IMAGE_BOUND_FORMAT 2u
#endif
/**
 * @brief Version two fixed header including the two capability counts.
 */
#ifndef CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES
#    define CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES 44u
#endif
/**
 * @brief Import count offset in version two.
 */
#ifndef CNOR_MODULE_IMAGE_IMPORT_COUNT_OFFSET
#    define CNOR_MODULE_IMAGE_IMPORT_COUNT_OFFSET 36u
#endif
/**
 * @brief Export count offset in version two.
 */
#ifndef CNOR_MODULE_IMAGE_EXPORT_COUNT_OFFSET
#    define CNOR_MODULE_IMAGE_EXPORT_COUNT_OFFSET 40u
#endif
/**
 * @brief Offset of exact version within a capability record.
 */
#ifndef CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET
#    define CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET 4u
#endif
/**
 * @brief Offset of the zero-padded terminated contract name.
 */
#ifndef CNOR_MODULE_IMAGE_CAP_NAME_OFFSET
#    define CNOR_MODULE_IMAGE_CAP_NAME_OFFSET 8u
#endif
/**
 * @brief Fixed capacity of the encoded contract including its terminator.
 */
#ifndef CNOR_MODULE_IMAGE_CAP_NAME_BYTES
#    define CNOR_MODULE_IMAGE_CAP_NAME_BYTES 32u
#endif
/**
 * @brief Encoded capability record size in bytes.
 */
#ifndef CNOR_MODULE_IMAGE_CAP_BYTES
#    define CNOR_MODULE_IMAGE_CAP_BYTES                                                            \
        (CNOR_MODULE_IMAGE_CAP_NAME_OFFSET + CNOR_MODULE_IMAGE_CAP_NAME_BYTES)
#endif
#endif
