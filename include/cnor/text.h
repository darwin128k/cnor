/**
 * @file
 * @brief Small freestanding text comparison contract for named interfaces.
 */
#ifndef CNOR_TEXT_H
#define CNOR_TEXT_H
#include <stdbool.h>

/**
 * @brief Compare two nonempty terminated strings exactly.
 * @param[in] left Readable terminated string, possibly null.
 * @param[in] right Readable terminated string, possibly null.
 * @return true only when both strings are nonempty and identical.
 */
bool
cnor_text_equal(const char *left, const char *right);
#endif
