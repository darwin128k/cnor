/**
 * @file
 * @brief Verify the PC real-time clock on simulated ports.
 */
#include "adapters/hardware/x86/port.h"
#include "adapters/hardware/x86/rtc/rtc.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Simulated clock chip.
 */
static struct
{
    /**
     * @brief Register values.
     */
    lh_u8_t registers[128];
    /**
     * @brief Selected register.
     */
    lh_u8_t index;
    /**
     * @brief Remaining status reads during an update.
     */
    unsigned updating;
    /**
     * @brief Seconds reads before the time moves to the next minute, zero for never.
     */
    unsigned countdown;
    /**
     * @brief Whether every reading shows another time.
     */
    bool unstable;
    /**
     * @brief Accesses that the driver must not make.
     */
    unsigned violations;
} chip;

lh_u8_t
cnor_x86_port_read8(lh_u16_t port)
{
    if (port != 0x71u)
    {
        ++chip.violations;
        return 0xffu;
    }
    if (chip.index == 0x0au && chip.updating)
    {
        --chip.updating;
        return 0xa6u;
    }
    lh_u8_t value = chip.registers[chip.index];
    if (!chip.index && chip.unstable)
    {
        chip.registers[0] ^= 1u;
    }
    if (!chip.index && chip.countdown && !--chip.countdown)
    {
        /* The old second is already read, and everything after it is new. */
        chip.registers[0] = 0x00u;
        chip.registers[2] = 0x00u;
        chip.registers[4] = 0x00u;
        chip.registers[7] = 0x01u;
        chip.registers[8] = 0x01u;
        chip.registers[9] = 0x27u;
    }
    return value;
}

void
cnor_x86_port_write8(lh_u16_t port, lh_u8_t value)
{
    if (port != 0x70u || value >= sizeof(chip.registers))
    {
        ++chip.violations;
        return;
    }
    chip.index = value;
}

/**
 * @brief Set the time registers of the chip.
 * @param[in] status Status register B.
 * @param[in] century Century register.
 * @param[in] year Year register.
 * @param[in] month Month register.
 * @param[in] day Day register.
 * @param[in] hour Hour register.
 * @param[in] minute Minute register.
 * @param[in] second Second register.
 */
static void
set(lh_u8_t status, lh_u8_t century, lh_u8_t year, lh_u8_t month, lh_u8_t day, lh_u8_t hour,
    lh_u8_t minute, lh_u8_t second)
{
    memset(&chip, 0, sizeof(chip));
    chip.registers[0x0a] = 0x26u;
    chip.registers[0x0b] = status;
    chip.registers[0x0d] = 0x80u;
    chip.registers[0x32] = century;
    chip.registers[9] = year;
    chip.registers[8] = month;
    chip.registers[7] = day;
    chip.registers[4] = hour;
    chip.registers[2] = minute;
    chip.registers[0] = second;
}

/**
 * @brief Read the clock and compare the result.
 * @param[in] year Expected year.
 * @param[in] month Expected month.
 * @param[in] day Expected day.
 * @param[in] hour Expected hour.
 * @param[in] minute Expected minute.
 * @param[in] second Expected second.
 * @return true if the clock answers with this time.
 */
static bool
shows(unsigned year, unsigned month, unsigned day, unsigned hour, unsigned minute, unsigned second)
{
    lh_datetime_t now;
    return cnor_x86_rtc_now(NULL, &now) && now.date.year == year && now.date.month == month &&
           now.date.day == day && now.time.hour == hour && now.time.minute == minute &&
           now.time.second == second && !chip.violations;
}

/**
 * @brief Check that the clock refuses to answer and leaves the result alone.
 * @return true for an unchanged result.
 */
static bool
refused(void)
{
    lh_datetime_t now, before;
    memset(&now, 0x5a, sizeof(now));
    memcpy(&before, &now, sizeof(now));
    return !cnor_x86_rtc_now(NULL, &now) && !memcmp(&before, &now, sizeof(now)) && !chip.violations;
}

/**
 * @brief Exercise one case.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    if (!strcmp(selected, "format"))
    {
        set(0x02u, 0x20u, 0x26u, 0x12u, 0x31u, 0x23u, 0x59u, 0x58u);
        lh_test_require(test, shows(2026, 12, 31, 23, 59, 58));
        set(0x06u, 21u, 7u, 12u, 31u, 23u, 59u, 58u);
        lh_test_require(test, shows(2107, 12, 31, 23, 59, 58));
        /* A clock face with twelve hours starts each half with twelve. */
        set(0x00u, 0x20u, 0x26u, 0x03u, 0x04u, 0x12u, 0x06u, 0x08u);
        lh_test_require(test, shows(2026, 3, 4, 0, 6, 8));
        chip.registers[4] = 0x92u;
        lh_test_require(test, shows(2026, 3, 4, 12, 6, 8));
        chip.registers[4] = 0x91u;
        lh_test_require(test, shows(2026, 3, 4, 23, 6, 8));
        chip.registers[4] = 0x11u;
        lh_test_require(test, shows(2026, 3, 4, 11, 6, 8));
        set(0x04u, 20u, 26u, 3u, 4u, 0x8bu, 6u, 8u);
        lh_test_require(test, shows(2026, 3, 4, 23, 6, 8));
        /* The century is a convention that a machine may ignore. */
        set(0x02u, 0xffu, 0x26u, 0x03u, 0x04u, 0x05u, 0x06u, 0x08u);
        lh_test_require(test, shows(2026, 3, 4, 5, 6, 8));
        chip.registers[0x32] = 0x19u;
        lh_test_require(test, shows(2026, 3, 4, 5, 6, 8));
        set(0x02u, 0x20u, 0x28u, 0x02u, 0x29u, 0x00u, 0x00u, 0x00u);
        lh_test_require(test, shows(2028, 2, 29, 0, 0, 0));
    }
    else if (!strcmp(selected, "update"))
    {
        set(0x02u, 0x20u, 0x26u, 0x12u, 0x31u, 0x23u, 0x59u, 0x59u);
        chip.updating = 1000u;
        lh_test_require(test, shows(2026, 12, 31, 23, 59, 59) && !chip.updating);
        for (unsigned i = 1u; i <= 2u; ++i)
        {
            set(0x02u, 0x20u, 0x26u, 0x12u, 0x31u, 0x23u, 0x59u, 0x59u);
            chip.countdown = i;
            lh_test_require(test, shows(2027, 1, 1, 0, 0, 0) && !chip.countdown);
        }
    }
    else
    {
        static const struct
        {
            /**
             * @brief Register with a wrong value.
             */
            lh_u8_t index;
            /**
             * @brief Wrong value.
             */
            lh_u8_t value;
        } wrong[] = {{0, 0x60}, {0, 0x0a}, {2, 0x60}, {4, 0x24}, {4, 0xa0}, {7, 0x00},
                     {7, 0x32}, {8, 0x00}, {8, 0x13}, {9, 0xa0}, {7, 0x3a}};

        lh_test_require(test, !strcmp(selected, "failure"));
        for (lh_usize_t i = 0; i < sizeof(wrong) / sizeof(wrong[0]); ++i)
        {
            set(0x02u, 0x20u, 0x26u, 0x12u, 0x31u, 0x23u, 0x59u, 0x59u);
            chip.registers[wrong[i].index] = wrong[i].value;
            lh_test_require(test, refused());
        }
        set(0x00u, 0x20u, 0x26u, 0x12u, 0x31u, 0x00u, 0x59u, 0x59u);
        lh_test_require(test, refused());
        chip.registers[4] = 0x13u;
        lh_test_require(test, refused());
        set(0x02u, 0x20u, 0x26u, 0x02u, 0x29u, 0x23u, 0x59u, 0x59u);
        lh_test_require(test, refused());
        set(0x02u, 0x20u, 0x26u, 0x12u, 0x31u, 0x23u, 0x59u, 0x58u);
        lh_test_require(test, !cnor_x86_rtc_now(NULL, NULL));
        chip.unstable = true;
        lh_test_require(test, refused());
        chip.unstable = false;
        chip.updating = UINT32_MAX;
        lh_test_require(test, refused());
        chip.updating = 0;
        chip.registers[0x0d] = 0;
        lh_test_require(test, refused());
        memset(chip.registers, 0xff, sizeof(chip.registers));
        lh_test_require(test, refused());
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("rtc", "format", run_case),
    lh_test_entry_initializer("rtc", "update", run_case),
    lh_test_entry_initializer("rtc", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
