/**
 * @file
 * @brief Memory access classification for synchronous exceptions.
 */
#ifndef CNOR_EXCEPTION_ACCESS_H
#define CNOR_EXCEPTION_ACCESS_H

/**
 * @brief Access attempted by the originating instruction.
 */
enum cnor_exception_access
{
    /**
     * @brief No applicable memory access classification.
     */
    CNOR_EXCEPTION_ACCESS_NONE = 0,
    /**
     * @brief A read access.
     */
    CNOR_EXCEPTION_ACCESS_READ,
    /**
     * @brief A write access.
     */
    CNOR_EXCEPTION_ACCESS_WRITE,
    /**
     * @brief An instruction fetch where the hardware reports it.
     */
    CNOR_EXCEPTION_ACCESS_EXECUTE
};
/**
 * @brief Alias for normalized exception access.
 */
typedef enum cnor_exception_access cnor_exception_access_t;
#endif
