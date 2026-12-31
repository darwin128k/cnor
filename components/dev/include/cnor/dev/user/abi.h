/**
 * @file
 * @brief Scalar input events and little-endian RGB565 rectangle request ABI.
 */
#ifndef CNOR_DEV_USER_ABI_H
#define CNOR_DEV_USER_ABI_H

/**
 * @brief Input key occupies low sixteen bits, action occupies the high sixteen.
 */
#ifndef CNOR_DEV_USER_INPUT_ACTION_SHIFT
#    define CNOR_DEV_USER_INPUT_ACTION_SHIFT 16u
#endif /* CNOR_DEV_USER_INPUT_ACTION_SHIFT */
/**
 * @brief Explicit queue-loss indication, not a key event.
 */
#ifndef CNOR_DEV_USER_INPUT_LOST
#    define CNOR_DEV_USER_INPUT_LOST 0xffffffffu
#endif /* CNOR_DEV_USER_INPUT_LOST */
/**
 * @brief Rectangle request contains x, y, width, height and RGB565 color.
 * Each member is a 32-bit little-endian word in this order.
 */
#ifndef CNOR_DEV_USER_FILL_WORDS
#    define CNOR_DEV_USER_FILL_WORDS 5u
#endif /* CNOR_DEV_USER_FILL_WORDS */
/**
 * @brief Size in bytes of each little-endian word.
 */
#ifndef CNOR_DEV_USER_FILL_WORD_BYTES
#    define CNOR_DEV_USER_FILL_WORD_BYTES 4u
#endif /* CNOR_DEV_USER_FILL_WORD_BYTES */
/**
 * @brief Maximum RGB565 color word.
 */
#ifndef CNOR_DEV_USER_FILL_COLOR_MAX
#    define CNOR_DEV_USER_FILL_COLOR_MAX 0xffffu
#endif /* CNOR_DEV_USER_FILL_COLOR_MAX */
/* These wire constants cannot vary between the user program and the kernel. */
#if CNOR_DEV_USER_FILL_WORDS != 5u || CNOR_DEV_USER_FILL_WORD_BYTES != 4u ||                       \
    CNOR_DEV_USER_INPUT_ACTION_SHIFT != 16u || CNOR_DEV_USER_FILL_COLOR_MAX != 0xffffu ||          \
    CNOR_DEV_USER_INPUT_LOST != 0xffffffffu
#    error "Incompatible version-one user device ABI"

#endif /* CNOR user device ABI constants */

#endif /* CNOR_DEV_USER_ABI_H */
