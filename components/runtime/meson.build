# Alternative Meson build of the CNOR runtime project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_module_runtime_lib = static_library('cnor_module_runtime',
    'src/cnor/module/runtime/runtime.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_dep, cnor_service_dep],
)
cnor_module_runtime_dep = declare_dependency(
    link_with: cnor_module_runtime_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_dep, cnor_service_dep],
)

cnor_module_irq_lib = static_library('cnor_module_irq',
    'src/cnor/module/irq/irq.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_irq_dep],
)
cnor_module_irq_dep = declare_dependency(
    link_with: cnor_module_irq_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_irq_dep],
)

cnor_module_timer_lib = static_library('cnor_module_timer',
    'src/cnor/module/timer/timer.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_timer_dep],
)
cnor_module_timer_dep = declare_dependency(
    link_with: cnor_module_timer_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_timer_dep],
)

cnor_module_deadline_lib = static_library('cnor_module_deadline',
    'src/cnor/module/deadline/deadline.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_deadline_dep],
)
cnor_module_deadline_dep = declare_dependency(
    link_with: cnor_module_deadline_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_deadline_dep],
)

cnor_module_task_lib = static_library('cnor_module_task',
    'src/cnor/module/task/task.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_scheduler_dep],
)
cnor_module_task_dep = declare_dependency(
    link_with: cnor_module_task_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep, cnor_scheduler_dep],
)

cnor_module_image_lib = static_library('cnor_module_image',
    'src/cnor/module/image/parse.c', 'src/cnor/module/image/image.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep],
)
cnor_module_image_dep = declare_dependency(
    link_with: cnor_module_image_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_runtime_dep],
)

cnor_module_image_signed_lib = static_library('cnor_module_image_signed',
    'src/cnor/module/image/signed/signed.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_dep],
)
cnor_module_image_signed_dep = declare_dependency(
    link_with: cnor_module_image_signed_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_dep],
)

cnor_module_resolver_lib = static_library('cnor_module_resolver',
    'src/cnor/module/resolver/resolver.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_signed_dep, cnor_load_source_dep],
)
cnor_module_resolver_dep = declare_dependency(
    link_with: cnor_module_resolver_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_signed_dep, cnor_load_source_dep],
)

cnor_device_catalog_lib = static_library('cnor_device_catalog',
    'src/cnor/device/catalog/catalog.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_dev_binding_dep,
        cnor_module_image_signed_dep,
        cnor_module_resolver_dep,
        cnor_load_source_dep,
    ],
)
cnor_device_catalog_dep = declare_dependency(
    link_with: cnor_device_catalog_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_dev_binding_dep,
        cnor_module_image_signed_dep,
        cnor_module_resolver_dep,
        cnor_load_source_dep,
    ],
)

cnor_module_arena_lib = static_library('cnor_module_arena',
    'src/cnor/module/arena/arena.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_module_arena_dep = declare_dependency(
    link_with: cnor_module_arena_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_module_arena_pool_lib = static_library('cnor_module_arena_pool',
    'src/cnor/module/arena/pool/pool.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_arena_dep],
)
cnor_module_arena_pool_dep = declare_dependency(
    link_with: cnor_module_arena_pool_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_arena_dep],
)

cnor_module_arena_tests_exe = executable('cnor_module_arena_tests',
    'tests/src/cnor/module/arena.c',
    dependencies: [cnor_test_dep, cnor_module_arena_dep],
)
test('cnor_module_arena_tests', cnor_module_arena_tests_exe)

cnor_module_pool_tests_exe = executable('cnor_module_pool_tests',
    'tests/src/cnor/module/pool.c',
    dependencies: [cnor_test_dep, cnor_module_arena_pool_dep],
)
test('cnor_module_pool_tests', cnor_module_pool_tests_exe)

cnor_module_resolver_tests_exe = executable('cnor_module_resolver_tests',
    'tests/src/cnor/module/resolver.c',
    dependencies: [cnor_test_dep, cnor_module_resolver_dep, cnor_load_source_memory_dep, cnor_module_irq_dep, cnor_module_timer_dep, cnor_module_deadline_dep, cnor_module_task_dep],
)
test('cnor_module_resolver_tests', cnor_module_resolver_tests_exe)

cnor_module_irq_tests_exe = executable('cnor_module_irq_tests',
    'tests/src/cnor/module/irq.c',
    dependencies: [cnor_test_dep, cnor_module_irq_dep],
)
test('cnor_module_irq_tests', cnor_module_irq_tests_exe)

cnor_module_timer_tests_exe = executable('cnor_module_timer_tests',
    'tests/src/cnor/module/timer.c',
    dependencies: [cnor_test_dep, cnor_module_timer_dep],
)
test('cnor_module_timer_tests', cnor_module_timer_tests_exe)

cnor_module_deadline_tests_exe = executable('cnor_module_deadline_tests',
    'tests/src/cnor/module/deadline.c',
    dependencies: [cnor_test_dep, cnor_module_deadline_dep],
)
test('cnor_module_deadline_tests', cnor_module_deadline_tests_exe)

cnor_module_task_tests_exe = executable('cnor_module_task_tests',
    'tests/src/cnor/module/task.c',
    dependencies: [cnor_test_dep, cnor_module_task_dep],
)
test('cnor_module_task_tests', cnor_module_task_tests_exe)

cnor_module_image_tests_exe = executable('cnor_module_image_tests',
    'tests/src/cnor/module/image.c',
    dependencies: [cnor_test_dep, cnor_module_image_dep],
)
test('cnor_module_image_tests', cnor_module_image_tests_exe)
