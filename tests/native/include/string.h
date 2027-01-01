/**
 * @file
 * @brief The string functions of C that the tests use, for machines without a C library.
 *
 * Only test programs see this header. Parts of CNOR use the functions of LH.
 */
#ifndef CNOR_TEST_NATIVE_STRING_H
#define CNOR_TEST_NATIVE_STRING_H

#include <stddef.h>

/**
 * @brief Copy bytes between separate buffers.
 * @param[out] target Destination of @p size bytes.
 * @param[in] source Source of @p size bytes.
 * @param[in] size Number of bytes.
 * @return @p target.
 */
void *
memcpy(void *target, const void *source, size_t size);

/**
 * @brief Copy bytes between buffers that may overlap.
 * @param[out] target Destination of @p size bytes.
 * @param[in] source Source of @p size bytes.
 * @param[in] size Number of bytes.
 * @return @p target.
 */
void *
memmove(void *target, const void *source, size_t size);

/**
 * @brief Fill a buffer with one byte.
 * @param[out] target Destination of @p size bytes.
 * @param[in] value Byte to store.
 * @param[in] size Number of bytes.
 * @return @p target.
 */
void *
memset(void *target, int value, size_t size);

/**
 * @brief Compare bytes.
 * @param[in] left First buffer of @p size bytes.
 * @param[in] right Second buffer of @p size bytes.
 * @param[in] size Number of bytes.
 * @return Zero when equal, otherwise the sign of the first difference.
 */
int
memcmp(const void *left, const void *right, size_t size);

/**
 * @brief Count the bytes before the terminator.
 * @param[in] text Terminated text.
 * @return Number of bytes.
 */
size_t
strlen(const char *text);

/**
 * @brief Copy a terminated text.
 * @param[out] target Destination with room for the text and its terminator.
 * @param[in] source Terminated text.
 * @return @p target.
 */
char *
strcpy(char *target, const char *source);

/**
 * @brief Compare terminated texts.
 * @param[in] left First text.
 * @param[in] right Second text.
 * @return Zero when equal, otherwise the sign of the first difference.
 */
int
strcmp(const char *left, const char *right);

/**
 * @brief Compare the beginnings of terminated texts.
 * @param[in] left First text.
 * @param[in] right Second text.
 * @param[in] size Number of bytes that matter.
 * @return Zero when equal, otherwise the sign of the first difference.
 */
int
strncmp(const char *left, const char *right, size_t size);

/**
 * @brief Find a text in another one.
 * @param[in] text Terminated text to search.
 * @param[in] part Terminated text to find.
 * @return First occurrence, or a null pointer.
 */
char *
strstr(const char *text, const char *part);

#endif /* CNOR_TEST_NATIVE_STRING_H */
