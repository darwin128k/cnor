# Alternative Meson build of the CNOR device project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_device_headers_dep = declare_dependency(
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, cnor_types_dep],
)

cnor_resource_lib = static_library('cnor_resource',
    'src/cnor/device/resource/resource.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)
cnor_resource_dep = declare_dependency(
    link_with: cnor_resource_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)

cnor_device_lib = static_library('cnor_device',
    'src/cnor/device/device.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_resource_dep, cnor_text_dep, cnor_types_dep],
)
cnor_device_dep = declare_dependency(
    link_with: cnor_device_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_resource_dep, cnor_text_dep, cnor_types_dep],
)

cnor_device_binding_lib = static_library('cnor_device_binding',
    'src/cnor/device/binding/binding.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_device_dep, cnor_types_dep],
)
cnor_device_binding_dep = declare_dependency(
    link_with: cnor_device_binding_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_device_dep, cnor_types_dep],
)

cnor_display_lib = static_library('cnor_display',
    'src/cnor/display/display.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_pixel_dep, cnor_math_dep, cnor_types_dep],
)
cnor_display_dep = declare_dependency(
    link_with: cnor_display_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_pixel_dep, cnor_math_dep, cnor_types_dep],
)

cnor_input_lib = static_library('cnor_input',
    'src/cnor/input/input.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)
cnor_input_dep = declare_dependency(
    link_with: cnor_input_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)

cnor_input_wait_lib = static_library('cnor_input_wait',
    'src/cnor/input/wait/wait.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_scheduler_dep, cnor_types_dep],
)
cnor_input_wait_dep = declare_dependency(
    link_with: cnor_input_wait_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_scheduler_dep, cnor_types_dep],
)

cnor_user_device_input_lib = static_library('cnor_user_device_input',
    'src/cnor/user/device/input.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, cnor_input_dep, cnor_types_dep],
)
cnor_user_device_input_dep = declare_dependency(
    link_with: cnor_user_device_input_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, cnor_input_dep, cnor_types_dep],
)

cnor_user_device_display_lib = static_library('cnor_user_device_display',
    'src/cnor/user/device/display.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_user_memory_dep, cnor_display_dep, cnor_types_dep, cnor_binary_dep],
)
cnor_user_device_display_dep = declare_dependency(
    link_with: cnor_user_device_display_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_user_memory_dep, cnor_display_dep, cnor_types_dep, cnor_binary_dep],
)

cnor_user_device_input_wait_lib = static_library('cnor_user_device_input_wait',
    'src/cnor/user/device/input/wait/wait.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_input_wait_dep, cnor_types_dep],
)
cnor_user_device_input_wait_dep = declare_dependency(
    link_with: cnor_user_device_input_wait_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_input_wait_dep, cnor_types_dep],
)

cnor_device_tests_exe = executable('cnor_device_tests',
    'tests/src/cnor/device.c',
    dependencies: [cnor_device_binding_dep],
)

cnor_display_tests_exe = executable('cnor_display_tests',
    'tests/src/cnor/display.c',
    dependencies: [cnor_display_dep],
)

cnor_input_wait_tests_exe = executable('cnor_input_wait_tests',
    'tests/src/cnor/input/wait.c',
    dependencies: [cnor_user_device_input_wait_dep, cnor_input_dep],
)

cnor_user_device_tests_exe = executable('cnor_user_device_tests',
    'tests/src/cnor/user/device.c',
    dependencies: [cnor_user_device_input_dep, cnor_user_device_display_dep],
)

cnor_input_tests_exe = executable('cnor_input_tests',
    'tests/src/cnor/input.c',
    dependencies: [cnor_input_dep],
)

test('device.lookup', cnor_device_tests_exe, args: ['lookup'])
test('device.resource', cnor_device_tests_exe, args: ['resource'])
test('device.descriptor', cnor_device_tests_exe, args: ['descriptor'])
test('device.preference', cnor_device_tests_exe, args: ['preference'])
test('device.fallback', cnor_device_tests_exe, args: ['fallback'])
test('device.unmatched', cnor_device_tests_exe, args: ['unmatched'])
test('device.ambiguous', cnor_device_tests_exe, args: ['ambiguous'])
test('device.invalid_driver', cnor_device_tests_exe, args: ['invalid_driver'])
test('device.probe_failure', cnor_device_tests_exe, args: ['probe_failure'])
test('device.remove_retry', cnor_device_tests_exe, args: ['remove_retry'])
test('device.instances', cnor_device_tests_exe, args: ['instances'])
test('device.recursive', cnor_device_tests_exe, args: ['recursive'])
test('display.region', cnor_display_tests_exe, args: ['region'])
test('display.absent', cnor_display_tests_exe, args: ['absent'])
test('display.invalid', cnor_display_tests_exe, args: ['invalid'])
test('display.bounds', cnor_display_tests_exe, args: ['bounds'])
test('display.extent', cnor_display_tests_exe, args: ['extent'])
test('display.overflow', cnor_display_tests_exe, args: ['overflow'])
test('display.format', cnor_display_tests_exe, args: ['format'])
test('display.failure', cnor_display_tests_exe, args: ['failure'])
test('input_wait.early', cnor_input_wait_tests_exe, args: ['early'])
test('input_wait.wake', cnor_input_wait_tests_exe, args: ['wake'])
test('input_wait.stale', cnor_input_wait_tests_exe, args: ['stale'])
test('input_wait.loss', cnor_input_wait_tests_exe, args: ['loss'])
test('input_wait.cancel', cnor_input_wait_tests_exe, args: ['cancel'])
test('input_wait.exclusive', cnor_input_wait_tests_exe, args: ['exclusive'])
test('input_wait.detach_retry', cnor_input_wait_tests_exe, args: ['detach_retry'])
test('user_device.cross_page', cnor_user_device_tests_exe, args: ['cross_page'])
test('user_device.foreign', cnor_user_device_tests_exe, args: ['foreign'])
test('user_device.bounds', cnor_user_device_tests_exe, args: ['bounds'])
test('user_device.fill', cnor_user_device_tests_exe, args: ['fill'])
test('user_device.input', cnor_user_device_tests_exe, args: ['input'])
test('input.invalid', cnor_input_tests_exe, args: ['invalid'])
test('input.empty', cnor_input_tests_exe, args: ['empty'])
test('input.fifo', cnor_input_tests_exe, args: ['fifo'])
test('input.loss', cnor_input_tests_exe, args: ['loss'])
test('input.independent', cnor_input_tests_exe, args: ['independent'])

cnor_flash_nor_lib = static_library('cnor_flash_nor',
    'src/cnor/flash/nor/nor.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)
cnor_flash_nor_dep = declare_dependency(
    link_with: cnor_flash_nor_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)

cnor_xip_lib = static_library('cnor_xip',
    'src/cnor/xip/xip.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)
cnor_xip_dep = declare_dependency(
    link_with: cnor_xip_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)

cnor_flash_nor_tests_exe = executable('cnor_flash_nor_tests',
    'tests/src/cnor/flash/nor.c',
    dependencies: [cnor_flash_nor_dep],
)
test('flash_nor.read', cnor_flash_nor_tests_exe, args: ['read'])
test('flash_nor.bounds', cnor_flash_nor_tests_exe, args: ['bounds'])
test('flash_nor.invalid', cnor_flash_nor_tests_exe, args: ['invalid'])
test('flash_nor.failure', cnor_flash_nor_tests_exe, args: ['failure'])

cnor_xip_tests_exe = executable('cnor_xip_tests',
    'tests/src/cnor/xip.c',
    dependencies: [cnor_xip_dep],
)
test('xip.valid', cnor_xip_tests_exe, args: ['valid'])
test('xip.bounds', cnor_xip_tests_exe, args: ['bounds'])
test('xip.alignment', cnor_xip_tests_exe, args: ['alignment'])
test('xip.overflow', cnor_xip_tests_exe, args: ['overflow'])
test('xip.invalid', cnor_xip_tests_exe, args: ['invalid'])
