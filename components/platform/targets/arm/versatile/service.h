/**
 * @file
 * @brief Verify a hardware-backed native time service through the portable registry.
 */
#ifndef CNOR_VERSATILE_SERVICE_H
#define CNOR_VERSATILE_SERVICE_H

#include "targets/arm/versatile/clock.h"
#include "cnor/types/boolean.h"

/**
 * @brief Publish, acquire, read and withdraw a live timer service.
 * @param[in,out] clock Active board clock; IRQ delivery initially masked.
 * @return true when actual IRQ ticks advance through the typed interface
 * and all registry leases and publications have been released.
 */
cnor_bool_t
cnor_versatile_service_probe(cnor_versatile_clock_t *clock);

#endif /* CNOR_VERSATILE_SERVICE_H */
