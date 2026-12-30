/**
 * @file
 * @brief States of an allocator-owned physical page slot.
 */
#ifndef CNOR_MEMORY_PHYSICAL_PAGE_H
#define CNOR_MEMORY_PHYSICAL_PAGE_H

/**
 * @brief Distinguish unavailable, free and currently owned pages.
 */
enum cnor_physical_page
{
    /**
     * @brief Outside available RAM or covered by an explicit reservation.
     */
    CNOR_PHYSICAL_UNAVAILABLE = 0,
    /**
     * @brief Available for allocation.
     */
    CNOR_PHYSICAL_FREE,
    /**
     * @brief Allocated to a caller.
     */
    CNOR_PHYSICAL_ALLOCATED
};
/**
 * @brief Alias for a page slot state.
 */
typedef enum cnor_physical_page cnor_physical_page_t;

#endif /* CNOR_MEMORY_PHYSICAL_PAGE_H */
