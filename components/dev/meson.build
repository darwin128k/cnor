# Alternative Meson build of the CNOR dev project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_dev_headers_dep = declare_dependency(
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, lh_dep],
)

cnor_dev_resource_lib = static_library('cnor_dev_resource',
    'src/cnor/dev/resource/resource.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_dev_resource_dep = declare_dependency(
    link_with: cnor_dev_resource_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_dev_lib = static_library('cnor_dev',
    'src/cnor/dev/dev.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_resource_dep, lh_dep],
)
cnor_dev_dep = declare_dependency(
    link_with: cnor_dev_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_resource_dep, lh_dep],
)

cnor_dev_binding_lib = static_library('cnor_dev_binding',
    'src/cnor/dev/binding/binding.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_dep, lh_dep],
)
cnor_dev_binding_dep = declare_dependency(
    link_with: cnor_dev_binding_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_dep, lh_dep],
)

cnor_dev_display_lib = static_library('cnor_dev_display',
    'src/cnor/dev/display/display.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_pixel_dep, lh_dep],
)
cnor_dev_display_dep = declare_dependency(
    link_with: cnor_dev_display_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_pixel_dep,
        lh_dep,
    ],
)

cnor_dev_input_lib = static_library('cnor_dev_input',
    'src/cnor/dev/input/input.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_dev_input_dep = declare_dependency(
    link_with: cnor_dev_input_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_dev_input_wait_lib = static_library('cnor_dev_input_wait',
    'src/cnor/dev/input/wait/wait.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_scheduler_dep, lh_dep],
)
cnor_dev_input_wait_dep = declare_dependency(
    link_with: cnor_dev_input_wait_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_scheduler_dep, lh_dep],
)

cnor_dev_user_input_lib = static_library('cnor_dev_user_input',
    'src/cnor/dev/user/input.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, cnor_dev_input_dep, lh_dep],
)
cnor_dev_user_input_dep = declare_dependency(
    link_with: cnor_dev_user_input_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, cnor_dev_input_dep, lh_dep],
)

cnor_dev_user_display_lib = static_library('cnor_dev_user_display',
    'src/cnor/dev/user/display.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_user_memory_dep, cnor_dev_display_dep, lh_dep],
)
cnor_dev_user_display_dep = declare_dependency(
    link_with: cnor_dev_user_display_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_user_memory_dep, cnor_dev_display_dep, lh_dep],
)

cnor_dev_user_input_wait_lib = static_library('cnor_dev_user_input_wait',
    'src/cnor/dev/user/input/wait/wait.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_input_wait_dep, lh_dep],
)
cnor_dev_user_input_wait_dep = declare_dependency(
    link_with: cnor_dev_user_input_wait_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_input_wait_dep, lh_dep],
)

cnor_dev_tests_exe = executable('cnor_dev_tests',
    'tests/src/cnor/dev.c',
    dependencies: [cnor_test_dep, cnor_dev_binding_dep],
)
test('cnor_dev_tests', cnor_dev_tests_exe)

cnor_dev_display_tests_exe = executable('cnor_dev_display_tests',
    'tests/src/cnor/dev/display.c',
    dependencies: [cnor_test_dep, cnor_dev_display_dep],
)
test('cnor_dev_display_tests', cnor_dev_display_tests_exe)

cnor_dev_input_wait_tests_exe = executable('cnor_dev_input_wait_tests',
    'tests/src/cnor/dev/input/wait.c',
    dependencies: [cnor_test_dep, cnor_dev_user_input_wait_dep, cnor_dev_input_dep],
)
test('cnor_dev_input_wait_tests', cnor_dev_input_wait_tests_exe)

cnor_dev_user_tests_exe = executable('cnor_dev_user_tests',
    'tests/src/cnor/dev/user.c',
    dependencies: [cnor_test_dep, cnor_dev_user_input_dep, cnor_dev_user_display_dep],
)
test('cnor_dev_user_tests', cnor_dev_user_tests_exe)

cnor_dev_input_tests_exe = executable('cnor_dev_input_tests',
    'tests/src/cnor/dev/input.c',
    dependencies: [cnor_test_dep, cnor_dev_input_dep],
)
test('cnor_dev_input_tests', cnor_dev_input_tests_exe)

cnor_dev_flash_nor_lib = static_library('cnor_dev_flash_nor',
    'src/cnor/dev/flash/nor/nor.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_dev_flash_nor_dep = declare_dependency(
    link_with: cnor_dev_flash_nor_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_dev_xip_lib = static_library('cnor_dev_xip',
    'src/cnor/dev/xip/xip.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_dev_xip_dep = declare_dependency(
    link_with: cnor_dev_xip_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_dev_flash_nor_tests_exe = executable('cnor_dev_flash_nor_tests',
    'tests/src/cnor/dev/flash/nor.c',
    dependencies: [cnor_test_dep, cnor_dev_flash_nor_dep],
)
test('cnor_dev_flash_nor_tests', cnor_dev_flash_nor_tests_exe)

cnor_dev_xip_tests_exe = executable('cnor_dev_xip_tests',
    'tests/src/cnor/dev/xip.c',
    dependencies: [cnor_test_dep, cnor_dev_xip_dep],
)
test('cnor_dev_xip_tests', cnor_dev_xip_tests_exe)
