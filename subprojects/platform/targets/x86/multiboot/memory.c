/**
 * @file
 * @brief Bind physical memory policy and identity addresses for the i386 smoke target.
 */
#include "targets/x86/multiboot/memory.h"
#include "targets/x86/multiboot/layout.h"
#include "cnor/memory/physical.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Linker-defined inclusive base of the live kernel image.
 */
extern cnor_uint8_t cnor_image_start[];

/**
 * @brief Linker-defined exclusive image end, including BSS and boot stack.
 */
extern cnor_uint8_t cnor_image_end[];

/**
 * @brief Caller-owned page metadata, reserved as part of the kernel image.
 */
static cnor_physical_page_t pages[CNOR_QEMU_PAGE_COUNT];

/**
 * @brief Independently check the probe address against every live reservation.
 * @param[in] config Valid physical arena configuration.
 * @param[in] address Candidate physical page base.
 * @return true for an aligned address within the arena and outside live storage.
 */
static cnor_bool_t
probe_address(const cnor_physical_config_t *config, cnor_uint64_t address)
{
    cnor_uint64_t end = address + config->page_size;
    if (address < config->arena.base ||
        address > config->arena.base + config->arena.size - config->page_size ||
        (address & (config->page_size - 1u)))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (address < span->base + span->size && span->base < end)
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_qemu_memory_test(const cnor_boot_info_t *boot, const cnor_multiboot_storage_t *storage,
                      cnor_physical_t *state)
{
    cnor_uintptr_t image_start = (cnor_uintptr_t)cnor_image_start;
    cnor_uintptr_t image_end = (cnor_uintptr_t)cnor_image_end;
    if (image_end <= image_start)
    {
        return CNOR_FALSE;
    }

    cnor_memory_span_t reserved[] = {
        {image_start, image_end - image_start}, storage->information, storage->map};
    cnor_physical_config_t config = {
        {CNOR_QEMU_PHYSICAL_BASE, CNOR_QEMU_PHYSICAL_LIMIT - CNOR_QEMU_PHYSICAL_BASE},
        CNOR_QEMU_PAGE_SIZE,
        boot->memory,
        boot->memory_count,
        reserved,
        sizeof(reserved) / sizeof(reserved[0])};
    cnor_uint64_t first;
    cnor_uint64_t second;
    if (!cnor_physical_init(state, pages, CNOR_QEMU_PAGE_COUNT, &config) ||
        !cnor_physical_allocate(state, &first) || !cnor_physical_allocate(state, &second) ||
        first == second || first > CNOR_UINTPTR_MAX || second > CNOR_UINTPTR_MAX ||
        !probe_address(&config, first) || !probe_address(&config, second))
    {
        return CNOR_FALSE;
    }

    volatile cnor_uint32_t *first_word = (volatile cnor_uint32_t *)(cnor_uintptr_t)first;
    volatile cnor_uint32_t *second_word = (volatile cnor_uint32_t *)(cnor_uintptr_t)second;
    *first_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    *second_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    if (*first_word != CNOR_QEMU_MEMORY_PATTERN_FIRST ||
        *second_word != CNOR_QEMU_MEMORY_PATTERN_SECOND || !cnor_physical_release(state, first) ||
        cnor_physical_release(state, first))
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t reused;
    return cnor_physical_allocate(state, &reused) && reused == first &&
           cnor_physical_release(state, reused) && cnor_physical_release(state, second);
}
