/**
 * @file
 * @brief Architecture-neutral synchronous exception classifications.
 */
#ifndef CNOR_EXCEPTION_KIND_H
#define CNOR_EXCEPTION_KIND_H

/**
 * @brief Supported synchronous exception categories.
 */
enum cnor_exception_kind
{
    /**
     * @brief A processor memory translation or permission exception.
     */
    CNOR_EXCEPTION_PAGE_FAULT = 1,
    /**
     * @brief An explicit breakpoint trap.
     */
    CNOR_EXCEPTION_BREAKPOINT
};
/**
 * @brief Alias for synchronous exception classification.
 */
typedef enum cnor_exception_kind cnor_exception_kind_t;

#endif /* CNOR_EXCEPTION_KIND_H */
