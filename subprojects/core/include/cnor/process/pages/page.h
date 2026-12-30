/**
 * @file
 * @brief Ownership record for one private user page.
 */
#ifndef CNOR_PROCESS_PAGES_PAGE_H
#define CNOR_PROCESS_PAGES_PAGE_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief One allocated physical frame and its optional installed user mapping.
 */
struct cnor_process_page
{
    /**
     * @brief Intended aligned virtual page base.
     */
    cnor_uint64_t address;
    /**
     * @brief Owned physical frame.
     */
    cnor_uint64_t physical;
    /**
     * @brief Whether the corresponding user mapping is installed.
     */
    cnor_bool_t mapped;
};
/**
 * @brief Alias for one process-owned page.
 */
typedef struct cnor_process_page cnor_process_page_t;

#endif /* CNOR_PROCESS_PAGES_PAGE_H */
