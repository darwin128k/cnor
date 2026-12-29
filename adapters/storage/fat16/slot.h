/**
 * @file
 * @brief Caller-owned open-file storage for the read-only FAT16 provider.
 */
#ifndef CNOR_FAT16_SLOT_H
#define CNOR_FAT16_SLOT_H
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Metadata of an open regular file.
 * Only the provider may change these fields while mounted.
 */
struct cnor_fat16_slot
{
    /**
     * @brief Whether this slot holds an open file.
     */
    bool open;
    /**
     * @brief First data cluster, zero for an empty file.
     */
    uint16_t first;
    /**
     * @brief Directory entry file length in bytes.
     */
    uint32_t size;
};
/**
 * @brief Alias for one open-file slot.
 */
typedef struct cnor_fat16_slot cnor_fat16_slot_t;
#endif
