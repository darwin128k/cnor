/**
 * @file
 * @brief Normalized reasons for synchronous exceptions.
 */
#ifndef CNOR_EXCEPTION_REASON_H
#define CNOR_EXCEPTION_REASON_H

/**
 * @brief Reason reported for the current exception.
 */
enum cnor_exception_reason
{
    /**
     * @brief No memory fault reason, for example a breakpoint.
     */
    CNOR_EXCEPTION_REASON_NONE = 0,
    /**
     * @brief The virtual address has no usable translation.
     */
    CNOR_EXCEPTION_NOT_PRESENT,
    /**
     * @brief The requested access violates mapping permissions.
     */
    CNOR_EXCEPTION_PROTECTION,
    /**
     * @brief A malformed hardware translation structure.
     */
    CNOR_EXCEPTION_TRANSLATION_INVALID
};
/**
 * @brief Alias for a normalized exception reason.
 */
typedef enum cnor_exception_reason cnor_exception_reason_t;

#endif /* CNOR_EXCEPTION_REASON_H */
