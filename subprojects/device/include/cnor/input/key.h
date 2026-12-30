/**
 * @file
 * @brief Normalized physical key identities, not characters or board scan codes.
 */
#ifndef CNOR_INPUT_KEY_H
#define CNOR_INPUT_KEY_H

/**
 * @brief Initial navigation, numeric keypad and phone key vocabulary.
 * Backends translate physical scan codes. Text and layouts belong above this interface.
 */
enum cnor_input_key
{
    /**
     * @brief Invalid or unmapped key.
     */
    CNOR_KEY_UNKNOWN = 0,
    /**
     * @brief Move up.
     */
    CNOR_KEY_UP,
    /**
     * @brief Move down.
     */
    CNOR_KEY_DOWN,
    /**
     * @brief Move left.
     */
    CNOR_KEY_LEFT,
    /**
     * @brief Move right.
     */
    CNOR_KEY_RIGHT,
    /**
     * @brief Confirm or enter.
     */
    CNOR_KEY_ENTER,
    /**
     * @brief Escape or return to the previous view.
     */
    CNOR_KEY_BACK,
    /**
     * @brief Left context-sensitive key.
     */
    CNOR_KEY_SOFT_LEFT,
    /**
     * @brief Right context-sensitive key.
     */
    CNOR_KEY_SOFT_RIGHT,
    /**
     * @brief Begin a call.
     */
    CNOR_KEY_CALL,
    /**
     * @brief End a call.
     */
    CNOR_KEY_END_CALL,
    /**
     * @brief Numeric key 0.
     */
    CNOR_KEY_0,
    /**
     * @brief Numeric key 1.
     */
    CNOR_KEY_1,
    /**
     * @brief Numeric key 2.
     */
    CNOR_KEY_2,
    /**
     * @brief Numeric key 3.
     */
    CNOR_KEY_3,
    /**
     * @brief Numeric key 4.
     */
    CNOR_KEY_4,
    /**
     * @brief Numeric key 5.
     */
    CNOR_KEY_5,
    /**
     * @brief Numeric key 6.
     */
    CNOR_KEY_6,
    /**
     * @brief Numeric key 7.
     */
    CNOR_KEY_7,
    /**
     * @brief Numeric key 8.
     */
    CNOR_KEY_8,
    /**
     * @brief Numeric key 9.
     */
    CNOR_KEY_9,
    /**
     * @brief Star key.
     */
    CNOR_KEY_STAR,
    /**
     * @brief Hash key.
     */
    CNOR_KEY_HASH,
    /**
     * @brief Exclusive end of the defined key range, not a key.
     */
    CNOR_KEY_COUNT
};
/**
 * @brief Alias for a normalized key identity.
 */
typedef enum cnor_input_key cnor_input_key_t;

#endif /* CNOR_INPUT_KEY_H */
