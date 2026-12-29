/**
 * @file
 * @brief Real separately linked freestanding C99 user executable fixture.
 */
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/call.h"
#include "targets/qemu/program/services/app.h"
#if defined(CNOR_QEMU_USE_VFS)
#    include "targets/qemu/program/file/app.h"
#endif
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Initialized writable ELF data, private to each loaded process.
 */
static volatile uint32_t initial = CNOR_QEMU_PROGRAM_INITIAL;
/**
 * @brief Uninitialized storage spanning more than a page.
 */
static volatile uint32_t zeroed[CNOR_QEMU_PROGRAM_BSS_WORDS];

/**
 * @brief Terminate the program with an explicit scalar result.
 * @param[in] status Exit code.
 */
static void
finish(uint32_t status)
{
    uint32_t ignored;
    (void)cnor_qemu_program_call(CNOR_QEMU_PROGRAM_EXIT, status, 0, &ignored);
    for (;;)
    {
    }
}

/**
 * @brief Publish a phase and wait for the other process without yielding.
 * @param[in] phase Local announced phase.
 * @param[in] expected Required peer phase.
 * @return true after the peer arrives, false for denied syscalls.
 */
static bool
rendezvous(uint32_t phase, uint32_t expected)
{
    uint32_t result;
    if (cnor_qemu_program_call(CNOR_QEMU_PROGRAM_PHASE, phase, 0, &result) != CNOR_QEMU_PROGRAM_OK)
    {
        return false;
    }
    do
    {
        if (cnor_qemu_program_call(CNOR_QEMU_PROGRAM_PEER, 0, 0, &result) != CNOR_QEMU_PROGRAM_OK)
        {
            return false;
        }
    } while (result < expected);
    return true;
}

void
cnor_qemu_program_main(void)
{
    uint32_t role;
    if (cnor_qemu_program_call(CNOR_QEMU_PROGRAM_ROLE, 0, 0, &role) != CNOR_QEMU_PROGRAM_OK ||
        (role < CNOR_QEMU_PROGRAM_PRIMARY || role > CNOR_QEMU_PROGRAM_LAST_ROLE) ||
        initial != CNOR_QEMU_PROGRAM_INITIAL)
    {
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    for (size_t i = 0; i < CNOR_QEMU_PROGRAM_BSS_WORDS; ++i)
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
#endif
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
        uint32_t ignored;
        (void)cnor_qemu_program_call(CNOR_QEMU_PROGRAM_YIELD, 0, 0, &ignored);
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    if (role == CNOR_QEMU_PROGRAM_WAIT_IPC || role == CNOR_QEMU_PROGRAM_WAIT_SLEEP)
    {
        uint32_t ignored;
        (void)cnor_qemu_program_call(CNOR_QEMU_PROGRAM_WAIT, 0, 0, &ignored);
        /* Cancellation must never return to this continuation. */
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    volatile uint32_t local = role;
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
        /* Terminate this process through a genuine user-mode protection fault. */
        volatile uint32_t *code = (volatile uint32_t *)(uintptr_t)CNOR_QEMU_PROGRAM_CODE;
        *code = role;
        finish(CNOR_QEMU_PROGRAM_FAILURE);
    }
    finish(CNOR_QEMU_PROGRAM_SUCCESS);
}
