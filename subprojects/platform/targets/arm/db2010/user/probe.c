/**
 * @file
 * @brief Run the same portable user application on real modeled device services.
 */
#include "targets/arm/db2010/user/probe.h"
#include "targets/arm/db2010/clock.h"
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/image.h"
#include "targets/qemu/program/services/layout.h"
#include "targets/qemu/arm/semihost.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "adapters/hardware/arm/process/process.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/db2010/keypad/keypad.h"
#include "adapters/hardware/db2010/lcd/lcd.h"
#include "adapters/hardware/db2010/pdi/register.h"
#include "cnor/device/binding.h"
#include "cnor/display/contract.h"
#include "cnor/service.h"
#include "cnor/user/service.h"
#include "cnor/user/service/abi.h"
#include "cnor/user/device/input.h"
#include "cnor/user/device/input/wait.h"
#include "cnor/input/wait.h"
#include "cnor/user/device/display.h"
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "cnor/elf32/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Two granted device operations and two live handle slots.
 */
#ifndef CNOR_DB2010_USER_GRANTS
#    define CNOR_DB2010_USER_GRANTS 2u

#endif /* CNOR_DB2010_USER_GRANTS */
/**
 * @brief Published normalized input service ID.
 */
#ifndef CNOR_DB2010_USER_INPUT_ID
#    define CNOR_DB2010_USER_INPUT_ID 1u

#endif /* CNOR_DB2010_USER_INPUT_ID */
/**
 * @brief Published display service ID.
 */
#ifndef CNOR_DB2010_USER_DISPLAY_ID
#    define CNOR_DB2010_USER_DISPLAY_ID 2u

#endif /* CNOR_DB2010_USER_DISPLAY_ID */
/**
 * @brief Expected up press and release interrupt count.
 */
#ifndef CNOR_DB2010_USER_KEY_IRQS
#    define CNOR_DB2010_USER_KEY_IRQS 2u

#endif /* CNOR_DB2010_USER_KEY_IRQS */

/**
 * @brief Trusted process-specific syscall and user-copy state.
 */
struct cnor_db2010_user_caller
{
    /**
     * @brief Process-local granted service namespace.
     */
    cnor_user_service_t handles;
    /**
     * @brief Exclusive input subscription detached before handle reclamation.
     */
    cnor_input_wait_t input_wait;
    /**
     * @brief Current CPU address-space selector.
     */
    cnor_space_t *cpu;
    /**
     * @brief Expected native root of this process.
     */
    void *native;
};
/**
 * @brief Alias for one trusted caller.
 */
typedef struct cnor_db2010_user_caller cnor_db2010_user_caller_t;

/**
 * @brief Pixel scratch belongs to the kernel and never to the user process.
 */
static cnor_uint8_t
    scratch[CNOR_QEMU_SERVICE_WIDTH * CNOR_QEMU_SERVICE_HEIGHT * CNOR_PIXEL_RGB565_BYTES];

/**
 * @brief Copy previously checked user virtual bytes from the active native root.
 * @param[in,out] context Trusted process caller.
 * @param[in] address Validated virtual address.
 * @param[out] destination Kernel-owned output.
 * @param[in] size Validated byte count.
 * @return true only when the expected address space remains active.
 */
static cnor_bool_t
read_user(void *context, cnor_uint32_t address, cnor_uint8_t *destination, cnor_size_t size)
{
    cnor_db2010_user_caller_t *caller = context;
    if (caller->cpu->active != caller->native || cnor_arm_irq_enabled())
    {
        return CNOR_FALSE;
    }
    const volatile cnor_uint8_t *source = (const volatile cnor_uint8_t *)(cnor_uintptr_t)address;
    for (cnor_size_t i = 0; i < size; ++i)
    {
        destination[i] = source[i];
    }
    return CNOR_TRUE;
}

/**
 * @brief Dispatch process-specific scalar calls, without exporting a native pointer.
 * @param[in,out] context Trusted caller state.
 * @param[in] request Untrusted register values.
 * @return Scalar result and continuation disposition.
 */
static cnor_syscall_result_t
call(void *context, const cnor_syscall_request_t *request)
{
    cnor_db2010_user_caller_t *caller = context;
    switch (request->number)
    {
    case CNOR_QEMU_PROGRAM_ROLE:
        return (cnor_syscall_result_t){CNOR_SYSCALL_RETURN, CNOR_SYSCALL_OK,
                                       CNOR_QEMU_PROGRAM_SERVICES};
    case CNOR_QEMU_PROGRAM_EXIT:
        return (cnor_syscall_result_t){CNOR_SYSCALL_EXIT, CNOR_SYSCALL_OK, request->first};
    default:
        return cnor_user_service_call(&caller->handles, request);
    }
}

/**
 * @brief Close still-open native service leases before private frames disappear.
 * @param[in,out] context Trusted process caller.
 * @param[in] image Terminal inactive process.
 * @return true once all descriptors are released.
 */
static cnor_bool_t
detach(void *context, const cnor_process_image_t *image)
{
    cnor_db2010_user_caller_t *caller = context;
    return caller->cpu->active != image->native && cnor_input_wait_close(&caller->input_wait) &&
           cnor_user_service_close_all(&caller->handles);
}

/**
 * @brief Set up a fresh native root, granting only supervisor access to MMIO.
 * @param[out] root Writable native root state.
 * @param[out] backend Writable mapping backend.
 * @param[out] space Writable portable virtual space.
 * @param[in] layout Board-native root and supervisor ranges.
 * @return true once all required mappings are installed.
 */
static cnor_bool_t
map_root(cnor_arm_paging_t *root, cnor_virtual_backend_t *backend, cnor_virtual_t *space,
         const cnor_qemu_arm_memory_t *layout)
{
    cnor_uintptr_t panel = CNOR_DB2010_PDI_BASE & ~(cnor_uintptr_t)(CNOR_ARM_PAGE_SIZE - 1u);
    return cnor_arm_paging_init(root, backend, layout->first.directory, layout->first.tables,
                                layout->first.count) &&
           cnor_virtual_init(space, CNOR_ARM_PAGE_SIZE, backend) &&
           cnor_qemu_arm_map_kernel(space, layout) &&
           cnor_virtual_map(space, layout->irq, layout->irq, CNOR_TRUE) &&
           cnor_virtual_map(space, layout->timer, layout->timer, CNOR_TRUE) &&
           cnor_virtual_map(space, CNOR_DB2010_KEYPAD_BASE, CNOR_DB2010_KEYPAD_BASE, CNOR_TRUE) &&
           cnor_virtual_map(space, panel, panel, CNOR_TRUE);
}

/**
 * @brief Load and execute a separate ELF with only two explicitly granted operations.
 * @param[in,out] physical Initialized physical allocator.
 * @param[in] layout Board-native memory binding.
 * @param[in,out] registry Live service registry.
 * @param[in] notification Live keypad readiness capability.
 * @param[in] cancel True to cancel the first blocked continuation instead of delivering input.
 * @return true on verified terminal cleanup.
 */
static cnor_bool_t
run_app(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout,
        cnor_service_registry_t *registry, const cnor_input_notification_t *notification,
        cnor_bool_t cancel)
{
    cnor_arm_paging_t root;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    if (!map_root(&root, &backend, &space, layout))
    {
        return CNOR_FALSE;
    }
    cnor_arm_process_context_t native_context;
    cnor_process_image_t native = {&space,    &root,           0,         0,
                                   CNOR_NULL, &native_context, CNOR_NULL, CNOR_NULL},
                         image;
    cnor_process_page_t records[CNOR_QEMU_PROGRAM_PAGES];
    cnor_process_pages_t pages;
    cnor_space_t cpu;
    cnor_db2010_user_caller_t caller;
    caller.cpu = &cpu;
    caller.native = &root;
    cnor_user_device_display_t display = {&pages, read_user, &caller, scratch, sizeof(scratch)};
    const cnor_user_service_grant_t grants[] = {
        {CNOR_QEMU_SERVICE_INPUT, CNOR_DB2010_USER_INPUT_ID, CNOR_INPUT_SOURCE_CONTRACT,
         CNOR_INPUT_SOURCE_VERSION, cnor_user_device_input, &caller.input_wait,
         cnor_user_device_input_wait},
        {CNOR_QEMU_SERVICE_DISPLAY, CNOR_DB2010_USER_DISPLAY_ID, CNOR_DISPLAY_CONTRACT,
         CNOR_DISPLAY_VERSION, cnor_user_device_fill, &display, CNOR_NULL}};
    cnor_user_service_slot_t handles[CNOR_DB2010_USER_GRANTS];
    cnor_syscall_t calls;
    static const cnor_syscall_entry_t entries[] = {
        {CNOR_QEMU_PROGRAM_ROLE, call},   {CNOR_USER_SERVICE_WAIT, call},
        {CNOR_QEMU_PROGRAM_EXIT, call},   {CNOR_USER_SERVICE_OPEN, call},
        {CNOR_USER_SERVICE_INVOKE, call}, {CNOR_USER_SERVICE_CLOSE, call}};
    if (!cnor_space_init(&cpu, cnor_arm_paging_select) ||
        !cnor_user_service_init(&caller.handles, registry, grants,
                                sizeof(grants) / sizeof(grants[0]), handles,
                                sizeof(handles) / sizeof(handles[0])) ||
        !cnor_syscall_init(&calls, entries, sizeof(entries) / sizeof(entries[0])) ||
        !cnor_process_pages_init(&pages, physical, &space, records, CNOR_QEMU_PROGRAM_PAGES,
                                 cnor_qemu_program_fill, CNOR_NULL))
    {
        return CNOR_FALSE;
    }
    if (!cnor_qemu_program_load(&pages, &native, CNOR_ELF32_MACHINE_ARM, 4u, &caller, &image))
    {
        (void)cnor_process_pages_release(&pages);
        return CNOR_FALSE;
    }
    cnor_process_instance_t process;
    cnor_process_instance_config_t config = {&cpu,    &calls, cnor_arm_process_enter, 2u, CNOR_NULL,
                                             &caller, detach};
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slot;
    if (!cnor_process_instance_init(&process, &pages, &image, &config) ||
        !cnor_scheduler_init(&scheduler, &slot, 1) ||
        !cnor_input_wait_init(&caller.input_wait, notification, &scheduler))
    {
        (void)cnor_process_pages_release(&pages);
        return CNOR_FALSE;
    }
    if (!cnor_process_instance_register(&process, &scheduler))
    {
        (void)cnor_input_wait_close(&caller.input_wait);
        (void)cnor_process_pages_release(&pages);
        return CNOR_FALSE;
    }
    if (!cancel)
    {
        cnor_arm_semihost_write("CNOR DB2010: user device ready\n");
    }
    cnor_scheduler_result_t result;
    cnor_uint32_t blocked = 0;
    cnor_bool_t waiting = CNOR_FALSE;
    do
    {
        result = cnor_scheduler_step(&scheduler);
        if (result == CNOR_SCHEDULER_WAITING)
        {
            if (cancel)
            {
                cnor_bool_t removed = cnor_process_instance_cancel(&process);
                const cnor_process_session_t *session = cnor_process_instance_session(&process);
                cnor_bool_t clean = removed && !cpu.active && process.reaped && !pages.count &&
                                    session->outcome == CNOR_PROCESS_CANCELLED &&
                                    caller.handles.sealed && !registry->leases;
                if (clean)
                {
                    cnor_arm_semihost_write("CNOR DB2010: cancelled input waiter OK\n");
                }
                return clean;
            }
            if (!waiting)
            {
                ++blocked;
                cnor_arm_semihost_write("CNOR DB2010: user input blocked\n");
            }
            waiting = CNOR_TRUE;
            cnor_arm_irq_wait();
        }
        else
        {
            waiting = CNOR_FALSE;
        }
    } while (result == CNOR_SCHEDULER_PROGRESS || result == CNOR_SCHEDULER_WAITING);
    const cnor_process_session_t *session = cnor_process_instance_session(&process);
    cnor_bool_t ok = !cancel && result == CNOR_SCHEDULER_IDLE &&
                     blocked == CNOR_DB2010_USER_KEY_IRQS && !cpu.active && process.reaped &&
                     !pages.count && session->outcome == CNOR_PROCESS_EXITED &&
                     session->exit_code == CNOR_QEMU_PROGRAM_SUCCESS && caller.handles.sealed &&
                     !registry->leases && cnor_process_instance_unregister(&process);
    if (!ok && !process.finished)
    {
        (void)cnor_process_instance_cancel(&process);
    }
    if (ok)
    {
        cnor_arm_semihost_write("CNOR DB2010: user input wait/wake OK\n");
    }
    return ok;
}

cnor_bool_t
cnor_db2010_user_service_probe(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout)
{
    cnor_db2010_clock_t clock;
    if (!cnor_db2010_clock_start(&clock))
    {
        return CNOR_FALSE;
    }
    static cnor_db2010_keypad_t keypad;
    static cnor_db2010_lcd_t lcd;
    keypad.dispatcher = &clock.dispatcher;
    static const char *const key_compatible[] = {"cnor,db2010-w810-keypad"};
    static const char *const lcd_compatible[] = {"cnor,db2010-w810-pio"};
    static const cnor_resource_t key_resources[] = {
        {"registers",
         CNOR_RESOURCE_MMIO,
         {.range = {CNOR_DB2010_KEYPAD_BASE, CNOR_DB2010_KEYPAD_EXTENT}}},
        {"interrupt",
         CNOR_RESOURCE_IRQ,
         {.irq = {CNOR_DB2010_IRQ_TERTIARY_DOMAIN, CNOR_DB2010_IRQ_KEYPAD_LINE}}}};
    static const cnor_resource_t lcd_resource = {
        "registers", CNOR_RESOURCE_MMIO, {.range = {CNOR_DB2010_PDI_BASE, CNOR_DB2010_PDI_EXTENT}}};
    const cnor_device_t key_device = {CNOR_DB2010_USER_INPUT_ID, key_compatible, 1, key_resources,
                                      sizeof(key_resources) / sizeof(key_resources[0])};
    const cnor_device_t lcd_device = {CNOR_DB2010_USER_DISPLAY_ID, lcd_compatible, 1, &lcd_resource,
                                      1};
    const cnor_driver_t *key_drivers[] = {&cnor_db2010_keypad_driver};
    const cnor_driver_t *lcd_drivers[] = {&cnor_db2010_lcd_driver};
    cnor_device_binding_t key_binding = {0}, lcd_binding = {0};
    cnor_bool_t key_bound =
        cnor_device_bind(&key_binding, &key_device, key_drivers, 1, &keypad) == CNOR_BINDING_OK;
    cnor_bool_t lcd_bound = key_bound && cnor_device_bind(&lcd_binding, &lcd_device, lcd_drivers, 1,
                                                          &lcd) == CNOR_BINDING_OK;
    cnor_bool_t ok = CNOR_FALSE;
    if (lcd_bound)
    {
        cnor_service_registry_t registry;
        const cnor_service_t *slots[CNOR_DB2010_USER_GRANTS];
        cnor_service_capability_t input[] = {
            {CNOR_INPUT_SOURCE_CONTRACT, CNOR_INPUT_SOURCE_VERSION, &keypad.source},
            {CNOR_INPUT_NOTIFICATION_CONTRACT, CNOR_INPUT_NOTIFICATION_VERSION,
             &keypad.notification}};
        cnor_service_capability_t screen = {CNOR_DISPLAY_CONTRACT, CNOR_DISPLAY_VERSION,
                                            &lcd.display};
        cnor_service_t key_service = {CNOR_DB2010_USER_INPUT_ID,       0, CNOR_NULL, 0, input,
                                      sizeof(input) / sizeof(input[0])};
        cnor_service_t lcd_service = {CNOR_DB2010_USER_DISPLAY_ID, 0, CNOR_NULL, 0, &screen, 1};
        ok = cnor_service_init(&registry, slots, CNOR_DB2010_USER_GRANTS) &&
             cnor_service_publish(&registry, &key_service) == CNOR_SERVICE_OK &&
             cnor_service_publish(&registry, &lcd_service) == CNOR_SERVICE_OK &&
             run_app(physical, layout, &registry, &keypad.notification, CNOR_TRUE) &&
             run_app(physical, layout, &registry, &keypad.notification, CNOR_FALSE) &&
             keypad.deliveries == CNOR_DB2010_USER_KEY_IRQS;
        ok = cnor_service_withdraw(&registry, lcd_service.id) == CNOR_SERVICE_OK && ok;
        ok = cnor_service_withdraw(&registry, key_service.id) == CNOR_SERVICE_OK && ok;
    }
    if (lcd_bound)
    {
        ok = cnor_device_unbind(&lcd_binding) == CNOR_BINDING_OK && ok;
    }
    if (key_bound)
    {
        ok = cnor_device_unbind(&key_binding) == CNOR_BINDING_OK && ok;
    }
    cnor_db2010_clock_stop(&clock);
    if (ok)
    {
        cnor_arm_semihost_write("CNOR DB2010: user device service OK\n");
    }
    return ok;
}
