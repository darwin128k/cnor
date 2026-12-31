/**
 * @file
 * @brief Outcome of reading console input.
 */
#ifndef CNOR_CONSOLE_READER_STATUS_H
#define CNOR_CONSOLE_READER_STATUS_H

/**
 * @brief Result of one nonblocking console read.
 */
enum cnor_console_reader_status
{
    /**
     * @brief No byte is available now.
     */
    CNOR_CONSOLE_READER_EMPTY = 0,
    /**
     * @brief At least one byte was delivered.
     */
    CNOR_CONSOLE_READER_DATA,
    /**
     * @brief Bytes were lost after everything delivered so far.
     */
    CNOR_CONSOLE_READER_LOST,
    /**
     * @brief Missing or invalid provider state or output.
     */
    CNOR_CONSOLE_READER_INVALID
};
/**
 * @brief Alias for a console read outcome.
 */
typedef enum cnor_console_reader_status cnor_console_reader_status_t;

#endif /* CNOR_CONSOLE_READER_STATUS_H */
