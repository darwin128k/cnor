/**
 * @file
 * @brief FAT on-disk constants; byte offsets are independent of host alignment.
 */
#ifndef CNOR_FS_FAT_FORMAT_H
#define CNOR_FS_FAT_FORMAT_H

#include "lh/core/numeric/fixed/limits.h"
/**
 * @brief Minimum boot record bytes.
 */
#ifndef CNOR_FS_FAT_BOOT_BYTES
#    define CNOR_FS_FAT_BOOT_BYTES 512u
#endif /* CNOR_FS_FAT_BOOT_BYTES */
/**
 * @brief Offset of the boot record signature.
 */
#ifndef CNOR_FS_FAT_SIGNATURE_OFFSET
#    define CNOR_FS_FAT_SIGNATURE_OFFSET 510u
#endif /* CNOR_FS_FAT_SIGNATURE_OFFSET */
/**
 * @brief Required little-endian boot signature.
 */
#ifndef CNOR_FS_FAT_SIGNATURE
#    define CNOR_FS_FAT_SIGNATURE 0xaa55u
#endif /* CNOR_FS_FAT_SIGNATURE */
/**
 * @brief BPB logical sector size offset.
 */
#ifndef CNOR_FS_FAT_SECTOR_OFFSET
#    define CNOR_FS_FAT_SECTOR_OFFSET 11u
#endif /* CNOR_FS_FAT_SECTOR_OFFSET */
/**
 * @brief BPB sectors per cluster offset.
 */
#ifndef CNOR_FS_FAT_CLUSTER_OFFSET
#    define CNOR_FS_FAT_CLUSTER_OFFSET 13u
#endif /* CNOR_FS_FAT_CLUSTER_OFFSET */
/**
 * @brief BPB reserved sector count offset.
 */
#ifndef CNOR_FS_FAT_RESERVED_OFFSET
#    define CNOR_FS_FAT_RESERVED_OFFSET 14u
#endif /* CNOR_FS_FAT_RESERVED_OFFSET */
/**
 * @brief BPB allocation table count offset.
 */
#ifndef CNOR_FS_FAT_COPIES_OFFSET
#    define CNOR_FS_FAT_COPIES_OFFSET 16u
#endif /* CNOR_FS_FAT_COPIES_OFFSET */
/**
 * @brief BPB root directory entry count offset.
 */
#ifndef CNOR_FS_FAT_ROOT_OFFSET
#    define CNOR_FS_FAT_ROOT_OFFSET 17u
#endif /* CNOR_FS_FAT_ROOT_OFFSET */
/**
 * @brief BPB 16-bit volume sector count offset.
 */
#ifndef CNOR_FS_FAT_TOTAL16_OFFSET
#    define CNOR_FS_FAT_TOTAL16_OFFSET 19u
#endif /* CNOR_FS_FAT_TOTAL16_OFFSET */
/**
 * @brief BPB sectors per allocation table offset.
 */
#ifndef CNOR_FS_FAT_FAT_OFFSET
#    define CNOR_FS_FAT_FAT_OFFSET 22u
#endif /* CNOR_FS_FAT_FAT_OFFSET */
/**
 * @brief BPB 32-bit volume sector count offset.
 */
#ifndef CNOR_FS_FAT_TOTAL32_OFFSET
#    define CNOR_FS_FAT_TOTAL32_OFFSET 32u
#endif /* CNOR_FS_FAT_TOTAL32_OFFSET */
/**
 * @brief Minimum supported filesystem sector size.
 */
#ifndef CNOR_FS_FAT_SECTOR_MIN
#    define CNOR_FS_FAT_SECTOR_MIN 512u
#endif /* CNOR_FS_FAT_SECTOR_MIN */
/**
 * @brief Maximum supported filesystem sector size.
 */
#ifndef CNOR_FS_FAT_SECTOR_MAX
#    define CNOR_FS_FAT_SECTOR_MAX 4096u
#endif /* CNOR_FS_FAT_SECTOR_MAX */
/**
 * @brief Maximum sectors per cluster.
 */
#ifndef CNOR_FS_FAT_CLUSTER_SECTORS_MAX
#    define CNOR_FS_FAT_CLUSTER_SECTORS_MAX 128u
#endif /* CNOR_FS_FAT_CLUSTER_SECTORS_MAX */
/**
 * @brief Largest cluster size supported by this conservative FAT subset, in bytes.
 */
#ifndef CNOR_FS_FAT_CLUSTER_BYTES_MAX
#    define CNOR_FS_FAT_CLUSTER_BYTES_MAX 32768u
#endif /* CNOR_FS_FAT_CLUSTER_BYTES_MAX */
/**
 * @brief Minimum cluster count identifying FAT16.
 */
#ifndef CNOR_FS_FAT_CLUSTERS_MIN
#    define CNOR_FS_FAT_CLUSTERS_MIN 4085u
#endif /* CNOR_FS_FAT_CLUSTERS_MIN */
/**
 * @brief Exclusive FAT16 cluster count limit and FAT32 lower bound.
 */
#ifndef CNOR_FS_FAT_CLUSTERS_LIMIT
#    define CNOR_FS_FAT_CLUSTERS_LIMIT 65525u
#endif /* CNOR_FS_FAT_CLUSTERS_LIMIT */
/**
 * @brief First data cluster number.
 */
#ifndef CNOR_FS_FAT_FIRST_CLUSTER
#    define CNOR_FS_FAT_FIRST_CLUSTER 2u
#endif /* CNOR_FS_FAT_FIRST_CLUSTER */
/**
 * @brief Largest unreserved FAT16 data cluster number.
 */
#ifndef CNOR_FS_FAT_LAST_CLUSTER
#    define CNOR_FS_FAT_LAST_CLUSTER 0xffefu
#endif /* CNOR_FS_FAT_LAST_CLUSTER */
/**
 * @brief Minimum FAT16 end-of-chain marker.
 */
#ifndef CNOR_FS_FAT_END_CLUSTER
#    define CNOR_FS_FAT_END_CLUSTER 0xfff8u
#endif /* CNOR_FS_FAT_END_CLUSTER */
/**
 * @brief Byte width of a FAT16 allocation entry.
 */
#ifndef CNOR_FS_FAT_FAT_ENTRY_BYTES
#    define CNOR_FS_FAT_FAT_ENTRY_BYTES 2u
#endif /* CNOR_FS_FAT_FAT_ENTRY_BYTES */
/**
 * @brief Byte width of an on-disk directory entry.
 */
#ifndef CNOR_FS_FAT_ENTRY_BYTES
#    define CNOR_FS_FAT_ENTRY_BYTES 32u
#endif /* CNOR_FS_FAT_ENTRY_BYTES */
/**
 * @brief Byte width of the padded short directory name.
 */
#ifndef CNOR_FS_FAT_NAME_BYTES
#    define CNOR_FS_FAT_NAME_BYTES 11u
#endif /* CNOR_FS_FAT_NAME_BYTES */
/**
 * @brief Byte width of the short name stem.
 */
#ifndef CNOR_FS_FAT_BASE_BYTES
#    define CNOR_FS_FAT_BASE_BYTES 8u
#endif /* CNOR_FS_FAT_BASE_BYTES */
/**
 * @brief Byte width of the short name extension.
 */
#ifndef CNOR_FS_FAT_EXT_BYTES
#    define CNOR_FS_FAT_EXT_BYTES 3u
#endif /* CNOR_FS_FAT_EXT_BYTES */
/**
 * @brief Directory entry attribute byte offset.
 */
#ifndef CNOR_FS_FAT_ATTR_OFFSET
#    define CNOR_FS_FAT_ATTR_OFFSET 11u
#endif /* CNOR_FS_FAT_ATTR_OFFSET */
/**
 * @brief Read-only file attribute.
 */
#ifndef CNOR_FS_FAT_ATTR_READ_ONLY
#    define CNOR_FS_FAT_ATTR_READ_ONLY 0x01u
#endif /* CNOR_FS_FAT_ATTR_READ_ONLY */
/**
 * @brief Volume label attribute; also excludes long-name records.
 */
#ifndef CNOR_FS_FAT_ATTR_VOLUME
#    define CNOR_FS_FAT_ATTR_VOLUME 0x08u
#endif /* CNOR_FS_FAT_ATTR_VOLUME */
/**
 * @brief Directory attribute.
 */
#ifndef CNOR_FS_FAT_ATTR_DIRECTORY
#    define CNOR_FS_FAT_ATTR_DIRECTORY 0x10u
#endif /* CNOR_FS_FAT_ATTR_DIRECTORY */
/**
 * @brief Reserved directory attribute bits.
 */
#ifndef CNOR_FS_FAT_ATTR_RESERVED
#    define CNOR_FS_FAT_ATTR_RESERVED 0xc0u
#endif /* CNOR_FS_FAT_ATTR_RESERVED */
/**
 * @brief Directory first-cluster high word offset; zero for FAT16.
 */
#ifndef CNOR_FS_FAT_HIGH_OFFSET
#    define CNOR_FS_FAT_HIGH_OFFSET 20u
#endif /* CNOR_FS_FAT_HIGH_OFFSET */
/**
 * @brief Directory first-cluster low word offset.
 */
#ifndef CNOR_FS_FAT_LOW_OFFSET
#    define CNOR_FS_FAT_LOW_OFFSET 26u
#endif /* CNOR_FS_FAT_LOW_OFFSET */
/**
 * @brief Directory regular-file length offset.
 */
#ifndef CNOR_FS_FAT_SIZE_OFFSET
#    define CNOR_FS_FAT_SIZE_OFFSET 28u
#endif /* CNOR_FS_FAT_SIZE_OFFSET */
/**
 * @brief Deleted directory entry marker.
 */
#ifndef CNOR_FS_FAT_DELETED
#    define CNOR_FS_FAT_DELETED 0xe5u
#endif /* CNOR_FS_FAT_DELETED */
/**
 * @brief Number of reserved allocation entries.
 */
#ifndef CNOR_FS_FAT_FAT_RESERVED
#    define CNOR_FS_FAT_FAT_RESERVED 2u
#endif /* CNOR_FS_FAT_FAT_RESERVED */
/**
 * @brief Bit width of one on-disk byte.
 */
#ifndef CNOR_FS_FAT_BYTE_SHIFT
#    define CNOR_FS_FAT_BYTE_SHIFT 8u
#endif /* CNOR_FS_FAT_BYTE_SHIFT */
/**
 * @brief BPB FAT32 sectors per allocation table offset.
 */
#ifndef CNOR_FS_FAT_FAT32_OFFSET
#    define CNOR_FS_FAT_FAT32_OFFSET 36u
#endif /* CNOR_FS_FAT_FAT32_OFFSET */
/**
 * @brief BPB FAT32 mirroring and active FAT flags offset.
 */
#ifndef CNOR_FS_FAT_FLAGS_OFFSET
#    define CNOR_FS_FAT_FLAGS_OFFSET 40u
#endif /* CNOR_FS_FAT_FLAGS_OFFSET */
/**
 * @brief BPB FAT32 format version offset.
 */
#ifndef CNOR_FS_FAT_VERSION_OFFSET
#    define CNOR_FS_FAT_VERSION_OFFSET 42u
#endif /* CNOR_FS_FAT_VERSION_OFFSET */
/**
 * @brief BPB FAT32 first root cluster offset.
 */
#ifndef CNOR_FS_FAT_ROOT_CLUSTER_OFFSET
#    define CNOR_FS_FAT_ROOT_CLUSTER_OFFSET 44u
#endif /* CNOR_FS_FAT_ROOT_CLUSTER_OFFSET */
/**
 * @brief Maximum supported FAT32 data cluster count.
 */
#ifndef CNOR_FS_FAT_FAT32_CLUSTERS_MAX
#    define CNOR_FS_FAT_FAT32_CLUSTERS_MAX 0x0fffffeeu
#endif /* CNOR_FS_FAT_FAT32_CLUSTERS_MAX */
/**
 * @brief Largest unreserved FAT32 data cluster number.
 */
#ifndef CNOR_FS_FAT_FAT32_LAST_CLUSTER
#    define CNOR_FS_FAT_FAT32_LAST_CLUSTER 0x0fffffefu
#endif /* CNOR_FS_FAT_FAT32_LAST_CLUSTER */
/**
 * @brief Minimum FAT32 end-of-chain marker.
 */
#ifndef CNOR_FS_FAT_FAT32_END_CLUSTER
#    define CNOR_FS_FAT_FAT32_END_CLUSTER 0x0ffffff8u
#endif /* CNOR_FS_FAT_FAT32_END_CLUSTER */
/**
 * @brief Defined low 28 bits of a FAT32 allocation entry.
 */
#ifndef CNOR_FS_FAT_FAT32_MASK
#    define CNOR_FS_FAT_FAT32_MASK 0x0fffffffu
#endif /* CNOR_FS_FAT_FAT32_MASK */
/**
 * @brief Byte width of a FAT32 allocation entry.
 */
#ifndef CNOR_FS_FAT_FAT32_ENTRY_BYTES
#    define CNOR_FS_FAT_FAT32_ENTRY_BYTES 4u
#endif /* CNOR_FS_FAT_FAT32_ENTRY_BYTES */
/**
 * @brief Mirroring disabled, only one FAT is active.
 */
#ifndef CNOR_FS_FAT_FAT32_SINGLE
#    define CNOR_FS_FAT_FAT32_SINGLE 0x0080u
#endif /* CNOR_FS_FAT_FAT32_SINGLE */
/**
 * @brief Active FAT index mask.
 */
#ifndef CNOR_FS_FAT_FAT32_ACTIVE
#    define CNOR_FS_FAT_FAT32_ACTIVE 0x000fu
#endif /* CNOR_FS_FAT_FAT32_ACTIVE */
/**
 * @brief Reserved FAT32 extended flag bits.
 */
#ifndef CNOR_FS_FAT_FAT32_FLAGS_RESERVED
#    define CNOR_FS_FAT_FAT32_FLAGS_RESERVED 0xff70u
#endif /* CNOR_FS_FAT_FAT32_FLAGS_RESERVED */
/**
 * @brief Reserved high bits of a FAT32 directory cluster.
 */
#ifndef CNOR_FS_FAT_HIGH_RESERVED
#    define CNOR_FS_FAT_HIGH_RESERVED 0xf000u
#endif /* CNOR_FS_FAT_HIGH_RESERVED */
/**
 * @brief Normalized end-of-chain result.
 */
#ifndef CNOR_FS_FAT_CHAIN_END
#    define CNOR_FS_FAT_CHAIN_END LH_U32_T_MAX
#endif /* CNOR_FS_FAT_CHAIN_END */
/**
 * @brief Long filename directory record attribute.
 */
#ifndef CNOR_FS_FAT_LFN_ATTR
#    define CNOR_FS_FAT_LFN_ATTR 0x0fu
#endif /* CNOR_FS_FAT_LFN_ATTR */
/**
 * @brief First on-disk record of a long-name sequence.
 */
#ifndef CNOR_FS_FAT_LFN_LAST
#    define CNOR_FS_FAT_LFN_LAST 0x40u
#endif /* CNOR_FS_FAT_LFN_LAST */
/**
 * @brief Long-name record ordinal mask.
 */
#ifndef CNOR_FS_FAT_LFN_ORD_MASK
#    define CNOR_FS_FAT_LFN_ORD_MASK 0x1fu
#endif /* CNOR_FS_FAT_LFN_ORD_MASK */
/**
 * @brief Reserved ordinal bits.
 */
#ifndef CNOR_FS_FAT_LFN_ORD_RESERVED
#    define CNOR_FS_FAT_LFN_ORD_RESERVED 0xa0u
#endif /* CNOR_FS_FAT_LFN_ORD_RESERVED */
/**
 * @brief Long-name record type offset.
 */
#ifndef CNOR_FS_FAT_LFN_TYPE_OFFSET
#    define CNOR_FS_FAT_LFN_TYPE_OFFSET 12u
#endif /* CNOR_FS_FAT_LFN_TYPE_OFFSET */
/**
 * @brief Long-name alias checksum offset.
 */
#ifndef CNOR_FS_FAT_LFN_CHECKSUM_OFFSET
#    define CNOR_FS_FAT_LFN_CHECKSUM_OFFSET 13u
#endif /* CNOR_FS_FAT_LFN_CHECKSUM_OFFSET */
/**
 * @brief UTF-16 units per long-name record.
 */
#ifndef CNOR_FS_FAT_LFN_UNITS
#    define CNOR_FS_FAT_LFN_UNITS 13u
#endif /* CNOR_FS_FAT_LFN_UNITS */
/**
 * @brief Maximum number of long-name records.
 */
#ifndef CNOR_FS_FAT_LFN_RECORDS
#    define CNOR_FS_FAT_LFN_RECORDS 20u
#endif /* CNOR_FS_FAT_LFN_RECORDS */
/**
 * @brief Maximum UTF-16 units in a long filename.
 */
#ifndef CNOR_FS_FAT_LFN_MAX
#    define CNOR_FS_FAT_LFN_MAX 255u
#endif /* CNOR_FS_FAT_LFN_MAX */
/**
 * @brief Long-name record padding code unit.
 */
#ifndef CNOR_FS_FAT_LFN_FILL
#    define CNOR_FS_FAT_LFN_FILL 0xffffu
#endif /* CNOR_FS_FAT_LFN_FILL */
/**
 * @brief First long-name fragment offset.
 */
#ifndef CNOR_FS_FAT_LFN_NAME1
#    define CNOR_FS_FAT_LFN_NAME1 1u
#endif /* CNOR_FS_FAT_LFN_NAME1 */
/**
 * @brief Second long-name fragment offset.
 */
#ifndef CNOR_FS_FAT_LFN_NAME2
#    define CNOR_FS_FAT_LFN_NAME2 14u
#endif /* CNOR_FS_FAT_LFN_NAME2 */
/**
 * @brief Third long-name fragment offset.
 */
#ifndef CNOR_FS_FAT_LFN_NAME3
#    define CNOR_FS_FAT_LFN_NAME3 28u
#endif /* CNOR_FS_FAT_LFN_NAME3 */
/**
 * @brief Number of UTF-16 units in the first fragment.
 */
#ifndef CNOR_FS_FAT_LFN_NAME1_UNITS
#    define CNOR_FS_FAT_LFN_NAME1_UNITS 5u
#endif /* CNOR_FS_FAT_LFN_NAME1_UNITS */
/**
 * @brief Number of UTF-16 units in the second fragment.
 */
#ifndef CNOR_FS_FAT_LFN_NAME2_UNITS
#    define CNOR_FS_FAT_LFN_NAME2_UNITS 6u
#endif /* CNOR_FS_FAT_LFN_NAME2_UNITS */
/**
 * @brief Number of UTF-16 units in the third fragment.
 */
#ifndef CNOR_FS_FAT_LFN_NAME3_UNITS
#    define CNOR_FS_FAT_LFN_NAME3_UNITS 2u
#endif /* CNOR_FS_FAT_LFN_NAME3_UNITS */
/**
 * @brief FAT32 BPB offset of the information sector number.
 */
#ifndef CNOR_FS_FAT_INFORMATION_OFFSET
#    define CNOR_FS_FAT_INFORMATION_OFFSET 48u
#endif /* CNOR_FS_FAT_INFORMATION_OFFSET */
/**
 * @brief Signature at the start of the information sector.
 */
#ifndef CNOR_FS_FAT_INFORMATION_LEAD
#    define CNOR_FS_FAT_INFORMATION_LEAD 0x41615252u
#endif /* CNOR_FS_FAT_INFORMATION_LEAD */
/**
 * @brief Signature in front of the free-cluster count.
 */
#ifndef CNOR_FS_FAT_INFORMATION_STRUCT
#    define CNOR_FS_FAT_INFORMATION_STRUCT 0x61417272u
#endif /* CNOR_FS_FAT_INFORMATION_STRUCT */
/**
 * @brief Offset of the second signature in the information sector.
 */
#ifndef CNOR_FS_FAT_INFORMATION_STRUCT_OFFSET
#    define CNOR_FS_FAT_INFORMATION_STRUCT_OFFSET 484u
#endif /* CNOR_FS_FAT_INFORMATION_STRUCT_OFFSET */
/**
 * @brief Offset of the free-cluster count in the information sector.
 */
#ifndef CNOR_FS_FAT_INFORMATION_FREE_OFFSET
#    define CNOR_FS_FAT_INFORMATION_FREE_OFFSET 488u
#endif /* CNOR_FS_FAT_INFORMATION_FREE_OFFSET */
/**
 * @brief Free-cluster count that promises nothing.
 */
#ifndef CNOR_FS_FAT_FREE_UNKNOWN
#    define CNOR_FS_FAT_FREE_UNKNOWN 0xffffffffu
#endif /* CNOR_FS_FAT_FREE_UNKNOWN */
/**
 * @brief Attribute of a file that no backup has seen yet.
 */
#ifndef CNOR_FS_FAT_ATTR_ARCHIVE
#    define CNOR_FS_FAT_ATTR_ARCHIVE 0x20u
#endif /* CNOR_FS_FAT_ATTR_ARCHIVE */
/**
 * @brief Directory record offset of the case flags of a short name.
 */
#ifndef CNOR_FS_FAT_CASE_OFFSET
#    define CNOR_FS_FAT_CASE_OFFSET 12u
#endif /* CNOR_FS_FAT_CASE_OFFSET */
/**
 * @brief Case flag of a base in lower case.
 */
#ifndef CNOR_FS_FAT_CASE_BASE
#    define CNOR_FS_FAT_CASE_BASE 0x08u
#endif /* CNOR_FS_FAT_CASE_BASE */
/**
 * @brief Case flag of an extension in lower case.
 */
#ifndef CNOR_FS_FAT_CASE_EXT
#    define CNOR_FS_FAT_CASE_EXT 0x10u
#endif /* CNOR_FS_FAT_CASE_EXT */
/**
 * @brief Directory record offset of the creation time in hundredths beyond its two seconds.
 */
#ifndef CNOR_FS_FAT_CREATED_FRACTION_OFFSET
#    define CNOR_FS_FAT_CREATED_FRACTION_OFFSET 13u
#endif /* CNOR_FS_FAT_CREATED_FRACTION_OFFSET */
/**
 * @brief Hundredths of one second.
 */
#ifndef CNOR_FS_FAT_FRACTIONS_PER_SECOND
#    define CNOR_FS_FAT_FRACTIONS_PER_SECOND 100u
#endif /* CNOR_FS_FAT_FRACTIONS_PER_SECOND */
/**
 * @brief Directory record offset of the creation time.
 */
#ifndef CNOR_FS_FAT_CREATED_TIME_OFFSET
#    define CNOR_FS_FAT_CREATED_TIME_OFFSET 14u
#endif /* CNOR_FS_FAT_CREATED_TIME_OFFSET */
/**
 * @brief Directory record offset of the creation date.
 */
#ifndef CNOR_FS_FAT_CREATED_OFFSET
#    define CNOR_FS_FAT_CREATED_OFFSET 16u
#endif /* CNOR_FS_FAT_CREATED_OFFSET */
/**
 * @brief Directory record offset of the last access date.
 */
#ifndef CNOR_FS_FAT_ACCESSED_OFFSET
#    define CNOR_FS_FAT_ACCESSED_OFFSET 18u
#endif /* CNOR_FS_FAT_ACCESSED_OFFSET */
/**
 * @brief Directory record offset of the last write time.
 */
#ifndef CNOR_FS_FAT_WRITTEN_TIME_OFFSET
#    define CNOR_FS_FAT_WRITTEN_TIME_OFFSET 22u
#endif /* CNOR_FS_FAT_WRITTEN_TIME_OFFSET */
/**
 * @brief Directory record offset of the last write date.
 */
#ifndef CNOR_FS_FAT_WRITTEN_OFFSET
#    define CNOR_FS_FAT_WRITTEN_OFFSET 24u
#endif /* CNOR_FS_FAT_WRITTEN_OFFSET */
/**
 * @brief First representable date, 1 January 1980.
 */
#ifndef CNOR_FS_FAT_DATE_FIRST
#    define CNOR_FS_FAT_DATE_FIRST 0x0021u
#endif /* CNOR_FS_FAT_DATE_FIRST */
/**
 * @brief First representable year.
 */
#ifndef CNOR_FS_FAT_YEAR_FIRST
#    define CNOR_FS_FAT_YEAR_FIRST 1980u
#endif /* CNOR_FS_FAT_YEAR_FIRST */
/**
 * @brief Last representable year.
 */
#ifndef CNOR_FS_FAT_YEAR_LAST
#    define CNOR_FS_FAT_YEAR_LAST 2107u
#endif /* CNOR_FS_FAT_YEAR_LAST */
/**
 * @brief First bit of the year within a packed date, above the month and the day.
 */
#ifndef CNOR_FS_FAT_YEAR_SHIFT
#    define CNOR_FS_FAT_YEAR_SHIFT 9u
#endif /* CNOR_FS_FAT_YEAR_SHIFT */
/**
 * @brief First bit of the month within a packed date, above the day.
 */
#ifndef CNOR_FS_FAT_MONTH_SHIFT
#    define CNOR_FS_FAT_MONTH_SHIFT 5u
#endif /* CNOR_FS_FAT_MONTH_SHIFT */
/**
 * @brief First bit of the hour within a packed time, above the minute.
 */
#ifndef CNOR_FS_FAT_HOUR_SHIFT
#    define CNOR_FS_FAT_HOUR_SHIFT 11u
#endif /* CNOR_FS_FAT_HOUR_SHIFT */
/**
 * @brief First bit of the minute within a packed time, above the half seconds.
 */
#ifndef CNOR_FS_FAT_MINUTE_SHIFT
#    define CNOR_FS_FAT_MINUTE_SHIFT 5u
#endif /* CNOR_FS_FAT_MINUTE_SHIFT */
/**
 * @brief Month of a packed date after its shift.
 */
#ifndef CNOR_FS_FAT_MONTH_MASK
#    define CNOR_FS_FAT_MONTH_MASK 0x0fu
#endif /* CNOR_FS_FAT_MONTH_MASK */
/**
 * @brief Day of a packed date.
 */
#ifndef CNOR_FS_FAT_DAY_MASK
#    define CNOR_FS_FAT_DAY_MASK 0x1fu
#endif /* CNOR_FS_FAT_DAY_MASK */
/**
 * @brief Minute of a packed time after its shift.
 */
#ifndef CNOR_FS_FAT_MINUTE_MASK
#    define CNOR_FS_FAT_MINUTE_MASK 0x3fu
#endif /* CNOR_FS_FAT_MINUTE_MASK */
/**
 * @brief Units of two seconds of a packed time.
 */
#ifndef CNOR_FS_FAT_SECOND_MASK
#    define CNOR_FS_FAT_SECOND_MASK 0x1fu
#endif /* CNOR_FS_FAT_SECOND_MASK */
/**
 * @brief Largest directory in bytes, 65536 records.
 */
#ifndef CNOR_FS_FAT_DIRECTORY_BYTES_MAX
#    define CNOR_FS_FAT_DIRECTORY_BYTES_MAX 0x200000u
#endif /* CNOR_FS_FAT_DIRECTORY_BYTES_MAX */

#endif /* CNOR_FS_FAT_FORMAT_H */
