/**
 * @file
 * @brief Real separately linked freestanding C11 user executable fixture.
 */
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/call.h"
#include "targets/qemu/program/services/app.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#if defined(CNOR_QEMU_USE_VFS)
#    include "targets/qemu/program/file/app.h"
#    include "targets/qemu/program/launch/app.h"

#endif /* defined(CNOR_QEMU_USE_VFS) */

/**
 * @brief Initialized writable ELF data, private to each loaded process.
 */
static volatile lh_u32_t initial = CNOR_QEMU_PROGRAM_INITIAL;
/**
 * @brief Uninitialized storage spanning more than a page.
 */
static volatile lh_u32_t zeroed[CNOR_QEMU_PROGRAM_BSS_WORDS];

/**
 * @brief Terminate the program with an explicit scalar result.
 * @param[in] status Exit code.
 */
static void
finish(lh_u32_t status)
{
    lh_u32_t ignored;
    (void)cnor_qemu_program_call(CNOR_QEMU_PROGRAM_EXIT, status, 0, &ignored);
    for (;;)
    {
    }
}

/**
 * @brief Provoke a genuine user-mode protection fault in the read-only code.
 * @param[in] value Word that must not arrive there.
 */
static void
trespass(lh_u32_t value)
{
    volatile lh_u32_t *code = (volatile lh_u32_t *)(lh_uaddr_t)CNOR_QEMU_PROGRAM_CODE;
    *code = value;
    finish(CNOR_QEMU_PROGRAM_FAILURE);
}

/**
 * @brief Publish a phase and wait for the other process without yielding.
 * @param[in] phase Local announced phase.
 * @param[in] expected Required peer phase.
 * @return true after the peer arrives, false for denied syscalls.
 */
static lh_bool_t
rendezvous(lh_u32_t phase, lh_u32_t expected)
{
    lh_u32_t result;
    if (cnor_qemu_program_call(CNOR_QEMU_PROGRAM_PHASE, phase, 0, &result) != CNOR_QEMU_PROGRAM_OK)
    {
        return lh_bool_false;
    }
    do
    {
        if (cnor_qemu_program_call(CNOR_QEMU_PROGRAM_PEER, 0, 0, &result) != CNOR_QEMU_PROGRAM_OK)
        {
            return lh_bool_false;
        }
    } while (result < expected);
    return lh_bool_true;
}

void
cnor_qemu_program_main(void)
{
    lh_u32_t role;
    if (cnor_qemu_program_call(CNOR_QEMU_PROGRAM_ROLE, 0, 0, &role) != CNOR_QEMU_PROGRAM_OK ||
        (role < CNOR_QEMU_PROGRAM_PRIMARY || role > CNOR_QEMU_PROGRAM_LAST_ROLE) ||
        initial != CNOR_QEMU_PROGRAM_INITIAL)
    {
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    for (lh_usize_t i = 0; i < CNOR_QEMU_PROGRAM_BSS_WORDS; ++i)
    {
        if (zeroed[i])
        {
            finish(CNOR_QEMU_PROGRAM_FAILURE);
        }
    }
#if defined(CNOR_QEMU_USE_VFS)
    if (role == CNOR_QEMU_PROGRAM_FILE)
    {
        finish(cnor_qemu_program_file_app() ? CNOR_QEMU_PROGRAM_SUCCESS
                                            : CNOR_QEMU_PROGRAM_FAILURE);
    }
    if (role == CNOR_QEMU_PROGRAM_FAULT)
    {
        trespass(role);
    }
    if (role == CNOR_QEMU_PROGRAM_LAUNCH)
    {
        finish(cnor_qemu_program_launch_app() ? CNOR_QEMU_PROGRAM_SUCCESS
                                              : CNOR_QEMU_PROGRAM_FAILURE);
    }

#endif /* defined(CNOR_QEMU_USE_VFS) */
    if (role == CNOR_QEMU_PROGRAM_SERVICES)
    {
        finish(cnor_qemu_program_services() ? CNOR_QEMU_PROGRAM_SUCCESS
                                            : CNOR_QEMU_PROGRAM_FAILURE);
    }
    if (role == CNOR_QEMU_PROGRAM_EXIT_ONLY)
    {
        finish(CNOR_QEMU_PROGRAM_SUCCESS);
    }
    if (role == CNOR_QEMU_PROGRAM_SUSPEND)
    {
        lh_u32_t ignored;
        (void)cnor_qemu_program_call(CNOR_QEMU_PROGRAM_YIELD, 0, 0, &ignored);
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    if (role == CNOR_QEMU_PROGRAM_WAIT_IPC || role == CNOR_QEMU_PROGRAM_WAIT_SLEEP)
    {
        lh_u32_t ignored;
        (void)cnor_qemu_program_call(CNOR_QEMU_PROGRAM_WAIT, 0, 0, &ignored);
        /* Cancellation must never return to this continuation. */
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    volatile lh_u32_t local = role;
    initial = role;
    zeroed[0] = role;
    zeroed[CNOR_QEMU_PROGRAM_BSS_WORDS - 1u] = role;
    if (role == CNOR_QEMU_PROGRAM_PRIMARY)
    {
        if (!rendezvous(CNOR_QEMU_PROGRAM_PHASE_ONE, CNOR_QEMU_PROGRAM_PHASE_ONE) ||
            !rendezvous(CNOR_QEMU_PROGRAM_PHASE_TWO, CNOR_QEMU_PROGRAM_PHASE_TWO))
        {
            finish(CNOR_QEMU_PROGRAM_FAILURE);
        }
    }
    else
    {
        if (!rendezvous(CNOR_QEMU_PROGRAM_PHASE_ONE, CNOR_QEMU_PROGRAM_PHASE_TWO) ||
            !rendezvous(CNOR_QEMU_PROGRAM_PHASE_TWO, CNOR_QEMU_PROGRAM_PHASE_TWO))
        {
            finish(CNOR_QEMU_PROGRAM_FAILURE);
        }
    }
    if (local != role || initial != role || zeroed[0] != role ||
        zeroed[CNOR_QEMU_PROGRAM_BSS_WORDS - 1u] != role)
    {
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    if (role == CNOR_QEMU_PROGRAM_SECONDARY)
    {
        trespass(role);
    }
    finish(CNOR_QEMU_PROGRAM_SUCCESS);
}
