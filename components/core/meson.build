# Alternative Meson build of the CNOR core project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_load_source_lib = static_library('cnor_load_source',
    'src/cnor/load/source/source.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_load_source_dep = declare_dependency(
    link_with: cnor_load_source_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_pixel_lib = static_library('cnor_pixel',
    'src/cnor/pixel/pixel.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_pixel_dep = declare_dependency(
    link_with: cnor_pixel_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_core_headers_dep = declare_dependency(
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_service_lib = static_library('cnor_service',
    'src/cnor/service/service.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_service_dep = declare_dependency(
    link_with: cnor_service_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_memory_map_lib = static_library('cnor_memory_map',
    'src/cnor/memory/map/map.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_memory_map_dep = declare_dependency(
    link_with: cnor_memory_map_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_memory_physical_lib = static_library('cnor_memory_physical',
    'src/cnor/memory/physical/physical.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_memory_map_dep],
)
cnor_memory_physical_dep = declare_dependency(
    link_with: cnor_memory_physical_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_memory_map_dep,
    ],
)

cnor_memory_virtual_lib = static_library('cnor_memory_virtual',
    'src/cnor/memory/virtual/virtual.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_memory_virtual_dep = declare_dependency(
    link_with: cnor_memory_virtual_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_memory_space_lib = static_library('cnor_memory_space',
    'src/cnor/memory/space/space.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_memory_space_dep = declare_dependency(
    link_with: cnor_memory_space_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_syscall_lib = static_library('cnor_syscall',
    'src/cnor/syscall/syscall.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_syscall_dep = declare_dependency(
    link_with: cnor_syscall_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_process_lib = static_library('cnor_process',
    'src/cnor/process/process.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_memory_virtual_dep, cnor_memory_space_dep, cnor_syscall_dep, lh_dep],
)
cnor_process_dep = declare_dependency(
    link_with: cnor_process_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_memory_virtual_dep, cnor_memory_space_dep, cnor_syscall_dep, lh_dep],
)

cnor_process_pages_lib = static_library('cnor_process_pages',
    'src/cnor/process/pages/pages.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_memory_physical_dep, cnor_memory_virtual_dep],
)
cnor_process_pages_dep = declare_dependency(
    link_with: cnor_process_pages_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_memory_physical_dep, cnor_memory_virtual_dep],
)

cnor_elf32_lib = static_library('cnor_elf32',
    'src/cnor/elf32/elf32.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_elf32_dep = declare_dependency(
    link_with: cnor_elf32_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
    ],
)

cnor_process_load_lib = static_library('cnor_process_load',
    'src/cnor/process/load/load.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_elf32_dep, cnor_process_pages_dep, cnor_process_dep],
)
cnor_process_load_dep = declare_dependency(
    link_with: cnor_process_load_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_elf32_dep, cnor_process_pages_dep, cnor_process_dep],
)

cnor_process_task_lib = static_library('cnor_process_task',
    'src/cnor/process/task/task.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_dep, lh_dep],
)
cnor_process_task_dep = declare_dependency(
    link_with: cnor_process_task_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_dep, lh_dep],
)

cnor_quantum_lib = static_library('cnor_quantum',
    'src/cnor/scheduler/quantum/quantum.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_quantum_dep = declare_dependency(
    link_with: cnor_quantum_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_process_preempt_lib = static_library('cnor_process_preempt',
    'src/cnor/process/preempt/preempt.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_task_dep, cnor_quantum_dep, lh_dep],
)
cnor_process_preempt_dep = declare_dependency(
    link_with: cnor_process_preempt_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_task_dep, cnor_quantum_dep, lh_dep],
)

cnor_event_lib = static_library('cnor_event',
    'src/cnor/event/event.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_event_dep = declare_dependency(
    link_with: cnor_event_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_scheduler_lib = static_library('cnor_scheduler',
    'src/cnor/scheduler/scheduler.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_event_dep, lh_dep],
)
cnor_scheduler_dep = declare_dependency(
    link_with: cnor_scheduler_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_event_dep, lh_dep],
)

cnor_process_instance_lib = static_library('cnor_process_instance',
    'src/cnor/process/instance/instance.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_preempt_dep, cnor_process_pages_dep, cnor_scheduler_dep, lh_dep],
)
cnor_process_instance_dep = declare_dependency(
    link_with: cnor_process_instance_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_process_preempt_dep, cnor_process_pages_dep, cnor_scheduler_dep, lh_dep],
)

cnor_user_service_lib = static_library('cnor_user_service',
    'src/cnor/user/service/service.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_service_dep, lh_dep],
)
cnor_user_service_dep = declare_dependency(
    link_with: cnor_user_service_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_service_dep, lh_dep],
)

cnor_user_memory_lib = static_library('cnor_user_memory',
    'src/cnor/user/memory/memory.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_process_pages_dep],
)
cnor_user_memory_dep = declare_dependency(
    link_with: cnor_user_memory_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_process_pages_dep],
)

cnor_user_memory_string_lib = static_library('cnor_user_memory_string',
    'src/cnor/user/memory/string/string.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_user_memory_dep],
)
cnor_user_memory_string_dep = declare_dependency(
    link_with: cnor_user_memory_string_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_user_memory_dep],
)

cnor_user_console_lib = static_library('cnor_user_console',
    'src/cnor/user/console/console.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_user_memory_dep, cnor_scheduler_dep],
)
cnor_user_console_dep = declare_dependency(
    link_with: cnor_user_console_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_user_memory_dep, cnor_scheduler_dep],
)

cnor_ipc_lib = static_library('cnor_ipc',
    'src/cnor/ipc/ipc.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_ipc_dep = declare_dependency(
    link_with: cnor_ipc_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_ipc_channel_lib = static_library('cnor_ipc_channel',
    'src/cnor/ipc/channel/channel.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_ipc_dep, cnor_scheduler_dep, lh_dep],
)
cnor_ipc_channel_dep = declare_dependency(
    link_with: cnor_ipc_channel_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_ipc_dep, cnor_scheduler_dep, lh_dep],
)

cnor_console_input_lib = static_library('cnor_console_input',
    'src/cnor/console/input/input.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_console_input_dep = declare_dependency(
    link_with: cnor_console_input_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_boot_lib = static_library('cnor_boot',
    'src/cnor/boot/boot.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_memory_map_dep, cnor_pixel_dep, lh_dep],
)
cnor_boot_dep = declare_dependency(
    link_with: cnor_boot_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_memory_map_dep, cnor_pixel_dep, lh_dep],
)

cnor_module_lib = static_library('cnor_module',
    'src/cnor/module/module.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_boot_dep, lh_dep],
)
cnor_module_dep = declare_dependency(
    link_with: cnor_module_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_boot_dep, lh_dep],
)

cnor_kernel_lib = static_library('cnor_kernel',
    'src/cnor/kernel/kernel.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_module_dep, lh_dep],
)
cnor_kernel_dep = declare_dependency(
    link_with: cnor_kernel_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_module_dep, lh_dep],
)

cnor_irq_lib = static_library('cnor_irq',
    'src/cnor/irq/irq.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_irq_dep = declare_dependency(
    link_with: cnor_irq_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_exception_lib = static_library('cnor_exception',
    'src/cnor/exception/exception.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_exception_dep = declare_dependency(
    link_with: cnor_exception_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_timer_lib = static_library('cnor_timer',
    'src/cnor/timer/timer.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_timer_dep = declare_dependency(
    link_with: cnor_timer_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_deadline_lib = static_library('cnor_deadline',
    'src/cnor/time/deadline/deadline.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_deadline_dep = declare_dependency(
    link_with: cnor_deadline_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_sleep_lib = static_library('cnor_sleep',
    'src/cnor/task/sleep/sleep.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_deadline_dep, cnor_scheduler_dep, lh_dep],
)
cnor_sleep_dep = declare_dependency(
    link_with: cnor_sleep_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_deadline_dep, cnor_scheduler_dep, lh_dep],
)

cnor_stack_task_lib = static_library('cnor_stack_task',
    'src/cnor/task/stack/stack.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_stack_task_dep = declare_dependency(
    link_with: cnor_stack_task_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_preempt_lib = static_library('cnor_preempt',
    'src/cnor/task/preempt/preempt.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_stack_task_dep, cnor_quantum_dep, cnor_scheduler_dep, lh_dep],
)
cnor_preempt_dep = declare_dependency(
    link_with: cnor_preempt_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_stack_task_dep, cnor_quantum_dep, cnor_scheduler_dep, lh_dep],
)

cnor_core_dep = declare_dependency(
    dependencies: [cnor_kernel_dep],
)

cnor_service_tests_exe = executable('cnor_service_tests',
    'tests/src/cnor/service.c',
    dependencies: [cnor_test_dep, cnor_service_dep],
)
test('cnor_service_tests', cnor_service_tests_exe)

cnor_user_service_tests_exe = executable('cnor_user_service_tests',
    'tests/src/cnor/user/service.c',
    dependencies: [cnor_test_dep, cnor_user_service_dep],
)
test('cnor_user_service_tests', cnor_user_service_tests_exe)

cnor_contract_tests_exe = executable('cnor_contract_tests',
    'tests/src/cnor/contracts.c',
    dependencies: [cnor_test_dep, cnor_core_dep],
)
test('cnor_contract_tests', cnor_contract_tests_exe)

cnor_irq_tests_exe = executable('cnor_irq_tests',
    'tests/src/cnor/irq.c',
    dependencies: [cnor_test_dep, cnor_irq_dep],
)
test('cnor_irq_tests', cnor_irq_tests_exe)

cnor_physical_tests_exe = executable('cnor_physical_tests',
    'tests/src/cnor/physical.c',
    dependencies: [cnor_test_dep, cnor_memory_physical_dep],
)
test('cnor_physical_tests', cnor_physical_tests_exe)

cnor_virtual_tests_exe = executable('cnor_virtual_tests',
    'tests/src/cnor/virtual.c',
    dependencies: [cnor_test_dep, cnor_memory_virtual_dep],
)
test('cnor_virtual_tests', cnor_virtual_tests_exe)

cnor_space_tests_exe = executable('cnor_space_tests',
    'tests/src/cnor/space.c',
    dependencies: [cnor_test_dep, cnor_memory_space_dep],
)
test('cnor_space_tests', cnor_space_tests_exe)

cnor_syscall_tests_exe = executable('cnor_syscall_tests',
    'tests/src/cnor/syscall.c',
    dependencies: [cnor_test_dep, cnor_syscall_dep],
)
test('cnor_syscall_tests', cnor_syscall_tests_exe)

cnor_process_tests_exe = executable('cnor_process_tests',
    'tests/src/cnor/process.c',
    dependencies: [cnor_test_dep, cnor_process_preempt_dep],
)
test('cnor_process_tests', cnor_process_tests_exe)

cnor_ipc_tests_exe = executable('cnor_ipc_tests',
    'tests/src/cnor/ipc.c',
    dependencies: [cnor_test_dep, cnor_ipc_dep],
)
test('cnor_ipc_tests', cnor_ipc_tests_exe)

cnor_user_console_tests_exe = executable('cnor_user_console_tests',
    'tests/src/cnor/user/console.c',
    dependencies: [cnor_test_dep, cnor_user_console_dep, cnor_console_input_dep],
)
test('cnor_user_console_tests', cnor_user_console_tests_exe)

cnor_console_tests_exe = executable('cnor_console_tests',
    'tests/src/cnor/console.c',
    dependencies: [cnor_test_dep, cnor_console_input_dep],
)
test('cnor_console_tests', cnor_console_tests_exe)

cnor_channel_tests_exe = executable('cnor_channel_tests',
    'tests/src/cnor/channel.c',
    dependencies: [cnor_test_dep, cnor_ipc_channel_dep],
)
test('cnor_channel_tests', cnor_channel_tests_exe)

cnor_exception_tests_exe = executable('cnor_exception_tests',
    'tests/src/cnor/exception.c',
    dependencies: [cnor_test_dep, cnor_exception_dep],
)
test('cnor_exception_tests', cnor_exception_tests_exe)

cnor_scheduler_tests_exe = executable('cnor_scheduler_tests',
    'tests/src/cnor/scheduler.c',
    dependencies: [cnor_test_dep, cnor_scheduler_dep],
)
test('cnor_scheduler_tests', cnor_scheduler_tests_exe)

cnor_wait_tests_exe = executable('cnor_wait_tests',
    'tests/src/cnor/wait.c',
    dependencies: [cnor_test_dep, cnor_scheduler_dep],
)
test('cnor_wait_tests', cnor_wait_tests_exe)

cnor_deadline_tests_exe = executable('cnor_deadline_tests',
    'tests/src/cnor/deadline.c',
    dependencies: [cnor_test_dep, cnor_deadline_dep],
)
test('cnor_deadline_tests', cnor_deadline_tests_exe)

cnor_sleep_tests_exe = executable('cnor_sleep_tests',
    'tests/src/cnor/sleep.c',
    dependencies: [cnor_test_dep, cnor_sleep_dep],
)
test('cnor_sleep_tests', cnor_sleep_tests_exe)

cnor_stack_tests_exe = executable('cnor_stack_tests',
    'tests/src/cnor/stack.c',
    dependencies: [cnor_test_dep, cnor_stack_task_dep],
)
test('cnor_stack_tests', cnor_stack_tests_exe)

cnor_preempt_tests_exe = executable('cnor_preempt_tests',
    'tests/src/cnor/preempt.c',
    dependencies: [cnor_test_dep, cnor_preempt_dep],
)
test('cnor_preempt_tests', cnor_preempt_tests_exe)

cnor_quantum_tests_exe = executable('cnor_quantum_tests',
    'tests/src/cnor/quantum.c',
    dependencies: [cnor_test_dep, cnor_quantum_dep],
)
test('cnor_quantum_tests', cnor_quantum_tests_exe)

cnor_timer_tests_exe = executable('cnor_timer_tests',
    'tests/src/cnor/timer.c',
    dependencies: [cnor_test_dep, cnor_timer_dep],
)
test('cnor_timer_tests', cnor_timer_tests_exe)

subdir('tests/src/cnor/elf32')

cnor_pixel_tests_exe = executable('cnor_pixel_tests',
    'tests/src/cnor/pixel.c',
    dependencies: [cnor_test_dep, cnor_pixel_dep],
)
test('cnor_pixel_tests', cnor_pixel_tests_exe)

cnor_load_source_tests_exe = executable('cnor_load_source_tests',
    'tests/src/cnor/load/source.c',
    dependencies: [cnor_test_dep, cnor_load_source_dep],
)
test('cnor_load_source_tests', cnor_load_source_tests_exe)

cnor_load_source_memory_lib = static_library('cnor_load_source_memory',
    'src/cnor/load/source/memory/memory.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_load_source_dep],
)
cnor_load_source_memory_dep = declare_dependency(
    link_with: cnor_load_source_memory_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_load_source_dep],
)

cnor_load_source_memory_tests_exe = executable('cnor_load_source_memory_tests',
    'tests/src/cnor/load/source/memory.c',
    dependencies: [cnor_test_dep, cnor_load_source_memory_dep],
)
test('cnor_load_source_memory_tests', cnor_load_source_memory_tests_exe)
