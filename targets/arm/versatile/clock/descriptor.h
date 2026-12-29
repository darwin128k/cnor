/**
 * @file
 * @brief Static Versatile/PB timer description and controller identity.
 */
#ifndef CNOR_VERSATILE_CLOCK_DESCRIPTOR_H
#define CNOR_VERSATILE_CLOCK_DESCRIPTOR_H
#include "cnor/device/descriptor.h"

/**
 * @brief Board-assigned identity of the SP804 channel-zero device.
 */
#ifndef CNOR_VERSATILE_TIMER_DEVICE
#    define CNOR_VERSATILE_TIMER_DEVICE 1u
#endif

/**
 * @brief Board-assigned PL190 interrupt domain identity.
 */
#ifndef CNOR_VERSATILE_VIC_DOMAIN
#    define CNOR_VERSATILE_VIC_DOMAIN 2u
#endif

/**
 * @brief Device register range in bytes for channel zero.
 */
#ifndef CNOR_VERSATILE_TIMER_EXTENT
#    define CNOR_VERSATILE_TIMER_EXTENT 0x20u
#endif

/**
 * @brief Board timer description, without any executable driver code.
 */
extern const cnor_device_t cnor_versatile_timer_device;
#endif
