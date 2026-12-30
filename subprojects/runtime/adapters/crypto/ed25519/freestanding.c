/**
 * @file
 * @brief Optional native compiler runtime support for upstream aggregate initialization.
 */
#include "cnor/types/size.h"

/**
 * @brief Fill bytes without a hosted C library.
 * Compilers may emit this call even for freestanding C aggregate initialization.
 * @param[out] destination Writable storage.
 * @param[in] value Byte value, converted to unsigned char.
 * @param[in] size Number of bytes.
 * @return Original destination.
 */
void *
memset(void *destination, int value, cnor_size_t size)
{
    volatile unsigned char *bytes = destination;
    for (cnor_size_t i = 0; i < size; ++i)
    {
        bytes[i] = (unsigned char)value;
    }
    return destination;
}
