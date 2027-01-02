/**
 * @file
 * @brief Selected volume variant for the shared FAT mutation tests.
 *
 * The build selects a variant, so each image reserves only its own medium.
 */
#ifndef CNOR_TEST_FS_FAT_VARIANT_H
#define CNOR_TEST_FS_FAT_VARIANT_H

/**
 * @def CNOR_TEST_FAT_WIDE
 * @brief Whether this test image uses FAT32 rather than FAT16.
 */
#ifndef CNOR_TEST_FAT_WIDE
#    define CNOR_TEST_FAT_WIDE 0
#endif /* CNOR_TEST_FAT_WIDE */

/**
 * @def CNOR_TEST_FAT_SECTORS
 * @brief Volume length in 512-byte sectors for the selected format.
 */
#ifndef CNOR_TEST_FAT_SECTORS
#    define CNOR_TEST_FAT_SECTORS (CNOR_TEST_FAT_WIDE ? 67072u : 5000u)
#endif /* CNOR_TEST_FAT_SECTORS */

/**
 * @def CNOR_TEST_FAT_SUITE
 * @brief Suite name for the selected format.
 */
#ifndef CNOR_TEST_FAT_SUITE
#    define CNOR_TEST_FAT_SUITE (CNOR_TEST_FAT_WIDE ? "fs.fat32" : "fs.fat16")
#endif /* CNOR_TEST_FAT_SUITE */

#endif /* CNOR_TEST_FS_FAT_VARIANT_H */
