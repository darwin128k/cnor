/**
 * @file
 * @brief End of a test run through semihosting.
 */
#include "targets/qemu/arm/semihost/finish.h"
#include "targets/qemu/arm/semihost.h"

void
cnor_arm_semihost_finish(void *context, lh_bool_t passed)
{
    (void)context;
    cnor_arm_semihost_exit(passed ? 0u : 1u);
}
