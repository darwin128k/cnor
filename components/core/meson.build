# Alternative Meson build of the CNOR core project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_core_headers_dep = declare_dependency(
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        lh_draw_pixel_format_dep,
    ],
)

cnor_service_lib = static_library('cnor_service',
    'src/cnor/service/service.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_text_dep, lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_service_dep = declare_dependency(
    link_with: cnor_service_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_text_dep, lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_memory_map_lib = static_library('cnor_memory_map',
    'src/cnor/memory/map/map.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep, lh_math_add_dep],
)
cnor_memory_map_dep = declare_dependency(
    link_with: cnor_memory_map_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_math_add_dep.partial_dependency(links: true, link_args: true),
    ],
)

cnor_memory_physical_lib = static_library('cnor_memory_physical',
    'src/cnor/memory/physical/physical.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_align_dep,
        cnor_memory_map_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_math_range_dep,
        lh_math_pow2_dep,
    ],
)
cnor_memory_physical_dep = declare_dependency(
    link_with: cnor_memory_physical_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        cnor_memory_map_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_math_range_dep.partial_dependency(links: true, link_args: true),
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
    ],
)

cnor_memory_virtual_lib = static_library('cnor_memory_virtual',
    'src/cnor/memory/virtual/virtual.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_math_pow2_dep, lh_math_align_dep, lh_bool_dep, lh_numeric_fixed_dep],
)
cnor_memory_virtual_dep = declare_dependency(
    link_with: cnor_memory_virtual_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        lh_bool_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_memory_space_lib = static_library('cnor_memory_space',
    'src/cnor/memory/space/space.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep],
)
cnor_memory_space_dep = declare_dependency(
    link_with: cnor_memory_space_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep],
)

cnor_syscall_lib = static_library('cnor_syscall',
    'src/cnor/syscall/syscall.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_syscall_dep = declare_dependency(
    link_with: cnor_syscall_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_process_lib = static_library('cnor_process',
    'src/cnor/process/process.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_memory_virtual_dep,
        cnor_memory_space_dep,
        cnor_syscall_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)
cnor_process_dep = declare_dependency(
    link_with: cnor_process_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_memory_virtual_dep,
        cnor_memory_space_dep,
        cnor_syscall_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_process_pages_lib = static_library('cnor_process_pages',
    'src/cnor/process/pages/pages.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_align_dep,
        cnor_memory_physical_dep,
        cnor_memory_virtual_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)
cnor_process_pages_dep = declare_dependency(
    link_with: cnor_process_pages_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        cnor_memory_physical_dep,
        cnor_memory_virtual_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_elf32_lib = static_library('cnor_elf32',
    'src/cnor/elf32/elf32.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_bit_endian_dep,
        lh_math_range_dep,
        lh_math_multiply_dep,
        lh_math_pow2_dep,
        lh_math_align_dep,
        lh_memory_view_dep,
    ],
)
cnor_elf32_dep = declare_dependency(
    link_with: cnor_elf32_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_bit_endian_dep.partial_dependency(links: true, link_args: true),
        lh_math_range_dep.partial_dependency(links: true, link_args: true),
        lh_math_multiply_dep.partial_dependency(links: true, link_args: true),
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        lh_memory_view_dep.partial_dependency(links: true, link_args: true),
    ],
)

cnor_process_load_lib = static_library('cnor_process_load',
    'src/cnor/process/load/load.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep,
        lh_math_align_dep,
        cnor_elf32_dep,
        cnor_process_pages_dep,
        cnor_process_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)
cnor_process_load_dep = declare_dependency(
    link_with: cnor_process_load_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        cnor_elf32_dep,
        cnor_process_pages_dep,
        cnor_process_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_process_task_lib = static_library('cnor_process_task',
    'src/cnor/process/task/task.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_dep, lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep, lh_addr_dep],
)
cnor_process_task_dep = declare_dependency(
    link_with: cnor_process_task_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_dep, lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep, lh_addr_dep],
)

cnor_quantum_lib = static_library('cnor_quantum',
    'src/cnor/scheduler/quantum/quantum.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)
cnor_quantum_dep = declare_dependency(
    link_with: cnor_quantum_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)

cnor_process_preempt_lib = static_library('cnor_process_preempt',
    'src/cnor/process/preempt/preempt.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_process_task_dep,
        cnor_quantum_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)
cnor_process_preempt_dep = declare_dependency(
    link_with: cnor_process_preempt_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_process_task_dep,
        cnor_quantum_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_event_lib = static_library('cnor_event',
    'src/cnor/event/event.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep],
)
cnor_event_dep = declare_dependency(
    link_with: cnor_event_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep],
)

cnor_scheduler_lib = static_library('cnor_scheduler',
    'src/cnor/scheduler/scheduler.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_event_dep, lh_bool_dep, lh_null_dep, lh_size_dep],
)
cnor_scheduler_dep = declare_dependency(
    link_with: cnor_scheduler_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_event_dep, lh_bool_dep, lh_null_dep, lh_size_dep],
)

cnor_process_instance_lib = static_library('cnor_process_instance',
    'src/cnor/process/instance/instance.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_process_preempt_dep,
        cnor_process_pages_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)
cnor_process_instance_dep = declare_dependency(
    link_with: cnor_process_instance_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_process_preempt_dep,
        cnor_process_pages_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_user_service_lib = static_library('cnor_user_service',
    'src/cnor/user/service/service.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_service_dep, lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_user_service_dep = declare_dependency(
    link_with: cnor_user_service_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_service_dep, lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_user_memory_lib = static_library('cnor_user_memory',
    'src/cnor/user/memory/memory.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_align_dep,
        cnor_process_pages_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)
cnor_user_memory_dep = declare_dependency(
    link_with: cnor_user_memory_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        cnor_process_pages_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_ipc_lib = static_library('cnor_ipc',
    'src/cnor/ipc/ipc.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_ipc_dep = declare_dependency(
    link_with: cnor_ipc_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_ipc_channel_lib = static_library('cnor_ipc_channel',
    'src/cnor/ipc/channel/channel.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_ipc_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)
cnor_ipc_channel_dep = declare_dependency(
    link_with: cnor_ipc_channel_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_ipc_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_boot_lib = static_library('cnor_boot',
    'src/cnor/boot/boot.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_memory_map_dep,
        lh_draw_pixel_dep,
        lh_bool_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)
cnor_boot_dep = declare_dependency(
    link_with: cnor_boot_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_memory_map_dep,
        lh_draw_pixel_dep,
        lh_bool_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_module_lib = static_library('cnor_module',
    'src/cnor/module/module.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_boot_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)
cnor_module_dep = declare_dependency(
    link_with: cnor_module_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_boot_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_kernel_lib = static_library('cnor_kernel',
    'src/cnor/kernel/kernel.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_module_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)
cnor_kernel_dep = declare_dependency(
    link_with: cnor_kernel_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_module_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_irq_lib = static_library('cnor_irq',
    'src/cnor/irq/irq.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_irq_dep = declare_dependency(
    link_with: cnor_irq_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_exception_lib = static_library('cnor_exception',
    'src/cnor/exception/exception.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)
cnor_exception_dep = declare_dependency(
    link_with: cnor_exception_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)

cnor_timer_lib = static_library('cnor_timer',
    'src/cnor/timer/timer.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep, lh_numeric_fixed_dep],
)
cnor_timer_dep = declare_dependency(
    link_with: cnor_timer_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep, lh_numeric_fixed_dep],
)

cnor_deadline_lib = static_library('cnor_deadline',
    'src/cnor/time/deadline/deadline.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep, lh_math_add_dep],
)
cnor_deadline_dep = declare_dependency(
    link_with: cnor_deadline_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_math_add_dep.partial_dependency(links: true, link_args: true),
    ],
)

cnor_sleep_lib = static_library('cnor_sleep',
    'src/cnor/task/sleep/sleep.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_deadline_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)
cnor_sleep_dep = declare_dependency(
    link_with: cnor_sleep_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_deadline_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_stack_task_lib = static_library('cnor_stack_task',
    'src/cnor/task/stack/stack.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep, lh_size_dep],
)
cnor_stack_task_dep = declare_dependency(
    link_with: cnor_stack_task_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_null_dep, lh_size_dep],
)

cnor_preempt_lib = static_library('cnor_preempt',
    'src/cnor/task/preempt/preempt.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_stack_task_dep,
        cnor_quantum_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)
cnor_preempt_dep = declare_dependency(
    link_with: cnor_preempt_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_stack_task_dep,
        cnor_quantum_dep,
        cnor_scheduler_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_core_dep = declare_dependency(
    dependencies: [cnor_kernel_dep],
)

cnor_service_tests_exe = executable('cnor_service_tests',
    'tests/src/cnor/service.c',
    dependencies: [cnor_service_dep],
)

cnor_user_service_tests_exe = executable('cnor_user_service_tests',
    'tests/src/cnor/user/service.c',
    dependencies: [cnor_user_service_dep],
)

cnor_contract_tests_exe = executable('cnor_contract_tests',
    'tests/src/cnor/contracts.c',
    dependencies: [cnor_core_dep],
)

cnor_irq_tests_exe = executable('cnor_irq_tests',
    'tests/src/cnor/irq.c',
    dependencies: [cnor_irq_dep],
)

cnor_physical_tests_exe = executable('cnor_physical_tests',
    'tests/src/cnor/physical.c',
    dependencies: [cnor_memory_physical_dep],
)

cnor_virtual_tests_exe = executable('cnor_virtual_tests',
    'tests/src/cnor/virtual.c',
    dependencies: [cnor_memory_virtual_dep],
)

cnor_space_tests_exe = executable('cnor_space_tests',
    'tests/src/cnor/space.c',
    dependencies: [cnor_memory_space_dep],
)

cnor_syscall_tests_exe = executable('cnor_syscall_tests',
    'tests/src/cnor/syscall.c',
    dependencies: [cnor_syscall_dep],
)

cnor_process_tests_exe = executable('cnor_process_tests',
    'tests/src/cnor/process.c',
    dependencies: [cnor_process_preempt_dep],
)

cnor_ipc_tests_exe = executable('cnor_ipc_tests',
    'tests/src/cnor/ipc.c',
    dependencies: [cnor_ipc_dep],
)

cnor_channel_tests_exe = executable('cnor_channel_tests',
    'tests/src/cnor/channel.c',
    dependencies: [cnor_ipc_channel_dep],
)

cnor_exception_tests_exe = executable('cnor_exception_tests',
    'tests/src/cnor/exception.c',
    dependencies: [cnor_exception_dep],
)

cnor_scheduler_tests_exe = executable('cnor_scheduler_tests',
    'tests/src/cnor/scheduler.c',
    dependencies: [cnor_scheduler_dep],
)

cnor_wait_tests_exe = executable('cnor_wait_tests',
    'tests/src/cnor/wait.c',
    dependencies: [cnor_scheduler_dep],
)

cnor_deadline_tests_exe = executable('cnor_deadline_tests',
    'tests/src/cnor/deadline.c',
    dependencies: [cnor_deadline_dep],
)

cnor_sleep_tests_exe = executable('cnor_sleep_tests',
    'tests/src/cnor/sleep.c',
    dependencies: [cnor_sleep_dep],
)

cnor_stack_tests_exe = executable('cnor_stack_tests',
    'tests/src/cnor/stack.c',
    dependencies: [cnor_stack_task_dep],
)

cnor_preempt_tests_exe = executable('cnor_preempt_tests',
    'tests/src/cnor/preempt.c',
    dependencies: [cnor_preempt_dep],
)

cnor_quantum_tests_exe = executable('cnor_quantum_tests',
    'tests/src/cnor/quantum.c',
    dependencies: [cnor_quantum_dep],
)

cnor_timer_tests_exe = executable('cnor_timer_tests',
    'tests/src/cnor/timer.c',
    dependencies: [cnor_timer_dep],
)

test('service.invalid', cnor_service_tests_exe, args: ['invalid'])
test('service.tree', cnor_service_tests_exe, args: ['tree'])
test('service.dependencies', cnor_service_tests_exe, args: ['dependencies'])
test('service.capacity', cnor_service_tests_exe, args: ['capacity'])
test('service.version', cnor_service_tests_exe, args: ['version'])
test('service.leases', cnor_service_tests_exe, args: ['leases'])
test('service.copied', cnor_service_tests_exe, args: ['copied'])
test('service.independent', cnor_service_tests_exe, args: ['independent'])
test('user_service.grant', cnor_user_service_tests_exe, args: ['grant'])
test('user_service.stale', cnor_user_service_tests_exe, args: ['stale'])
test('user_service.isolation', cnor_user_service_tests_exe, args: ['isolation'])
test('user_service.capacity', cnor_user_service_tests_exe, args: ['capacity'])
test('user_service.terminal', cnor_user_service_tests_exe, args: ['terminal'])
test('user_service.invalid', cnor_user_service_tests_exe, args: ['invalid'])
test('user_service.exhaustion', cnor_user_service_tests_exe, args: ['exhaustion'])
test('user_service.wait', cnor_user_service_tests_exe, args: ['wait'])
test('contracts.headless', cnor_contract_tests_exe, args: ['headless'])
test('contracts.boot_invalid', cnor_contract_tests_exe, args: ['boot_invalid'])
test('contracts.framebuffer', cnor_contract_tests_exe, args: ['framebuffer'])
test('contracts.order', cnor_contract_tests_exe, args: ['order'])
test('contracts.missing', cnor_contract_tests_exe, args: ['missing'])
test('contracts.cycle', cnor_contract_tests_exe, args: ['cycle'])
test('contracts.duplicate', cnor_contract_tests_exe, args: ['duplicate'])
test('contracts.failure', cnor_contract_tests_exe, args: ['failure'])
test('contracts.capacity', cnor_contract_tests_exe, args: ['capacity'])
test('irq.order', cnor_irq_tests_exe, args: ['order'])
test('irq.unbound', cnor_irq_tests_exe, args: ['unbound'])
test('irq.invalid', cnor_irq_tests_exe, args: ['invalid'])
test('irq.duplicate', cnor_irq_tests_exe, args: ['duplicate'])
test('irq.unbind', cnor_irq_tests_exe, args: ['unbind'])
test('irq.independent', cnor_irq_tests_exe, args: ['independent'])
test('physical.map', cnor_physical_tests_exe, args: ['map'])
test('physical.alignment', cnor_physical_tests_exe, args: ['alignment'])
test('physical.reservation', cnor_physical_tests_exe, args: ['reservation'])
test('physical.exhaustion', cnor_physical_tests_exe, args: ['exhaustion'])
test('physical.release', cnor_physical_tests_exe, args: ['release'])
test('physical.capacity', cnor_physical_tests_exe, args: ['capacity'])
test('physical.invalid', cnor_physical_tests_exe, args: ['invalid'])
test('physical.high', cnor_physical_tests_exe, args: ['high'])
test('physical.empty', cnor_physical_tests_exe, args: ['empty'])
test('physical.holes', cnor_physical_tests_exe, args: ['holes'])
test('virtual.invalid', cnor_virtual_tests_exe, args: ['invalid'])
test('virtual.alignment', cnor_virtual_tests_exe, args: ['alignment'])
test('virtual.mapping', cnor_virtual_tests_exe, args: ['mapping'])
test('virtual.duplicate', cnor_virtual_tests_exe, args: ['duplicate'])
test('virtual.unmap', cnor_virtual_tests_exe, args: ['unmap'])
test('virtual.offset', cnor_virtual_tests_exe, args: ['offset'])
test('virtual.failure', cnor_virtual_tests_exe, args: ['failure'])
test('virtual.wide', cnor_virtual_tests_exe, args: ['wide'])
test('virtual.user', cnor_virtual_tests_exe, args: ['user'])
test('space.selection', cnor_space_tests_exe)
test('syscall.invalid', cnor_syscall_tests_exe, args: ['invalid'])
test('syscall.dispatch', cnor_syscall_tests_exe, args: ['dispatch'])
test('syscall.unknown', cnor_syscall_tests_exe, args: ['unknown'])
test('syscall.nested', cnor_syscall_tests_exe, args: ['nested'])
test('syscall.bad_result', cnor_syscall_tests_exe, args: ['bad_result'])
test('process.exit', cnor_process_tests_exe, args: ['exit'])
test('process.fault', cnor_process_tests_exe, args: ['fault'])
test('process.invalid_mapping', cnor_process_tests_exe, args: ['invalid_mapping'])
test('process.entry_failure', cnor_process_tests_exe, args: ['entry_failure'])
test('process.yield', cnor_process_tests_exe, args: ['yield'])
test('process.block', cnor_process_tests_exe, args: ['block'])
test('process.task', cnor_process_tests_exe, args: ['task'])
test('process.preempt', cnor_process_tests_exe, args: ['preempt'])
test('ipc.invalid', cnor_ipc_tests_exe, args: ['invalid'])
test('ipc.empty', cnor_ipc_tests_exe, args: ['empty'])
test('ipc.ownership', cnor_ipc_tests_exe, args: ['ownership'])
test('ipc.wrap', cnor_ipc_tests_exe, args: ['wrap'])
test('channel.early', cnor_channel_tests_exe, args: ['early'])
test('channel.blocked', cnor_channel_tests_exe, args: ['blocked'])
test('channel.stale', cnor_channel_tests_exe, args: ['stale'])
test('channel.denied', cnor_channel_tests_exe, args: ['denied'])
test('channel.close_waiting', cnor_channel_tests_exe, args: ['close_waiting'])
test('channel.close_queued', cnor_channel_tests_exe, args: ['close_queued'])
test('exception.resume', cnor_exception_tests_exe, args: ['resume'])
test('exception.stop', cnor_exception_tests_exe, args: ['stop'])
test('exception.invalid', cnor_exception_tests_exe, args: ['invalid'])
test('exception.nested', cnor_exception_tests_exe, args: ['nested'])
test('exception.invalid_action', cnor_exception_tests_exe, args: ['invalid_action'])
test('exception.breakpoint', cnor_exception_tests_exe, args: ['breakpoint'])
test('exception.unknown_access', cnor_exception_tests_exe, args: ['unknown_access'])
test('exception.recovery', cnor_exception_tests_exe, args: ['recovery'])
test('scheduler.order', cnor_scheduler_tests_exe, args: ['order'])
test('scheduler.empty', cnor_scheduler_tests_exe, args: ['empty'])
test('scheduler.capacity', cnor_scheduler_tests_exe, args: ['capacity'])
test('scheduler.duplicate', cnor_scheduler_tests_exe, args: ['duplicate'])
test('scheduler.failure', cnor_scheduler_tests_exe, args: ['failure'])
test('scheduler.busy', cnor_scheduler_tests_exe, args: ['busy'])
test('scheduler.single', cnor_scheduler_tests_exe, args: ['single'])
test('scheduler.cancel_ready', cnor_scheduler_tests_exe, args: ['cancel_ready'])
test('scheduler.remove_order', cnor_scheduler_tests_exe, args: ['remove_order'])
test('wait.token', cnor_wait_tests_exe, args: ['token'])
test('wait.early', cnor_wait_tests_exe, args: ['early'])
test('wait.blocked', cnor_wait_tests_exe, args: ['blocked'])
test('wait.peer', cnor_wait_tests_exe, args: ['peer'])
test('wait.multiple', cnor_wait_tests_exe, args: ['multiple'])
test('wait.race', cnor_wait_tests_exe, args: ['race'])
test('wait.invalid', cnor_wait_tests_exe, args: ['invalid'])
test('wait.mismatch', cnor_wait_tests_exe, args: ['mismatch'])
test('wait.cancel_waiter', cnor_wait_tests_exe, args: ['cancel_waiter'])
test('deadline.exact', cnor_deadline_tests_exe, args: ['exact'])
test('deadline.order', cnor_deadline_tests_exe, args: ['order'])
test('deadline.tie', cnor_deadline_tests_exe, args: ['tie'])
test('deadline.cancel', cnor_deadline_tests_exe, args: ['cancel'])
test('deadline.capacity', cnor_deadline_tests_exe, args: ['capacity'])
test('deadline.overflow', cnor_deadline_tests_exe, args: ['overflow'])
test('deadline.reentrant', cnor_deadline_tests_exe, args: ['reentrant'])
test('deadline.invalid', cnor_deadline_tests_exe, args: ['invalid'])
test('sleep.early', cnor_sleep_tests_exe, args: ['early'])
test('sleep.waiting', cnor_sleep_tests_exe, args: ['waiting'])
test('sleep.reuse', cnor_sleep_tests_exe, args: ['reuse'])
test('sleep.invalid', cnor_sleep_tests_exe, args: ['invalid'])
test('sleep.cancel_waiting', cnor_sleep_tests_exe, args: ['cancel_waiting'])
test('sleep.cancel_early', cnor_sleep_tests_exe, args: ['cancel_early'])
test('sleep.cancel_retry', cnor_sleep_tests_exe, args: ['cancel_retry'])
test('stack.complete', cnor_stack_tests_exe, args: ['complete'])
test('stack.failure', cnor_stack_tests_exe, args: ['failure'])
test('stack.invalid', cnor_stack_tests_exe, args: ['invalid'])
test('stack.inactive', cnor_stack_tests_exe, args: ['inactive'])
test('preempt.complete', cnor_preempt_tests_exe, args: ['complete'])
test('preempt.invalid', cnor_preempt_tests_exe, args: ['invalid'])
test('preempt.idle', cnor_preempt_tests_exe, args: ['idle'])
test('preempt.mask_violation', cnor_preempt_tests_exe, args: ['mask_violation'])
test('quantum.invalid', cnor_quantum_tests_exe, args: ['invalid'])
test('quantum.budget', cnor_quantum_tests_exe, args: ['budget'])
test('quantum.reset', cnor_quantum_tests_exe, args: ['reset'])
test('quantum.single', cnor_quantum_tests_exe, args: ['single'])
test('quantum.saturation', cnor_quantum_tests_exe, args: ['saturation'])
test('timer.events', cnor_timer_tests_exe, args: ['events'])
test('timer.inactive', cnor_timer_tests_exe, args: ['inactive'])
test('timer.invalid', cnor_timer_tests_exe, args: ['invalid'])
test('timer.busy', cnor_timer_tests_exe, args: ['busy'])
test('timer.failure', cnor_timer_tests_exe, args: ['failure'])

subdir('tests/src/cnor/elf32')
