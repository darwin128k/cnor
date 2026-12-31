/**
 * @file
 * @brief SD bus contract, independent of the host controller.
 */
#ifndef CNOR_FS_SD_TRANSPORT_H
#define CNOR_FS_SD_TRANSPORT_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Form of the answer to one command.
 */
enum cnor_fs_sd_response
{
    /**
     * @brief The card does not answer.
     */
    CNOR_FS_SD_RESPONSE_NONE = 0,
    /**
     * @brief One word with a checksum.
     */
    CNOR_FS_SD_RESPONSE_SHORT,
    /**
     * @brief One word without a valid checksum.
     */
    CNOR_FS_SD_RESPONSE_OPEN,
    /**
     * @brief Four words with a checksum, the most significant one first.
     */
    CNOR_FS_SD_RESPONSE_LONG
};
/**
 * @brief Alias for the form of an answer.
 */
typedef enum cnor_fs_sd_response cnor_fs_sd_response_t;

/**
 * @brief Send one command without data.
 * @param[in,out] context Live powered host controller.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[in] kind Form of the answer.
 * @param[out] response One word, four words for a long answer, or NULL for none.
 * @return true if the expected answer arrived in time.
 */
typedef lh_bool_t (*cnor_fs_sd_command_fn_t)(void *context, lh_u8_t index, lh_u32_t argument,
                                             cnor_fs_sd_response_t kind, lh_u32_t *response);

/**
 * @brief Send one command and receive one 512-byte block.
 * @param[in,out] context Live powered host controller.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[out] data 512 writable bytes, possibly partial on failure.
 * @param[out] response Short answer to the command.
 * @return true after a complete block with a valid checksum.
 */
typedef lh_bool_t (*cnor_fs_sd_receive_fn_t)(void *context, lh_u8_t index, lh_u32_t argument,
                                             lh_u8_t *data, lh_u32_t *response);

/**
 * @brief Send one command and one 512-byte block.
 * @param[in,out] context Live powered host controller.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[in] data 512 readable bytes.
 * @param[out] response Short answer to the command.
 * @return true once the card has accepted the block; it may still be storing it.
 */
typedef lh_bool_t (*cnor_fs_sd_send_fn_t)(void *context, lh_u8_t index, lh_u32_t argument,
                                          const lh_u8_t *data, lh_u32_t *response);

/**
 * @brief Leave the slow clock of the identification.
 * @param[in,out] context Live powered host controller.
 */
typedef void (*cnor_fs_sd_accelerate_fn_t)(void *context);

/**
 * @brief Borrowed synchronous host controller with one powered card slot.
 */
struct cnor_fs_sd_transport
{
    /**
     * @brief Required command callback.
     */
    cnor_fs_sd_command_fn_t command;
    /**
     * @brief Required block receiver.
     */
    cnor_fs_sd_receive_fn_t receive;
    /**
     * @brief Required block sender.
     */
    cnor_fs_sd_send_fn_t send;
    /**
     * @brief Required clock change.
     */
    cnor_fs_sd_accelerate_fn_t accelerate;
    /**
     * @brief Borrowed exclusive controller state.
     */
    void *context;
};
/**
 * @brief Alias for one host controller.
 */
typedef struct cnor_fs_sd_transport cnor_fs_sd_transport_t;

#endif /* CNOR_FS_SD_TRANSPORT_H */
