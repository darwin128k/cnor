# Alternative Meson build of the CNOR dev project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_dev_headers_dep = declare_dependency(
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_core_headers_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
    ],
)

cnor_dev_resource_lib = static_library('cnor_dev_resource',
    'src/cnor/dev/resource/resource.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)
cnor_dev_resource_dep = declare_dependency(
    link_with: cnor_dev_resource_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)

cnor_dev_lib = static_library('cnor_dev',
    'src/cnor/dev/dev.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_dev_resource_dep,
        lh_text_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)
cnor_dev_dep = declare_dependency(
    link_with: cnor_dev_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_dev_resource_dep,
        lh_text_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_dev_binding_lib = static_library('cnor_dev_binding',
    'src/cnor/dev/binding/binding.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_dep, lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_dev_binding_dep = declare_dependency(
    link_with: cnor_dev_binding_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_dep, lh_bool_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_dev_display_lib = static_library('cnor_dev_display',
    'src/cnor/dev/display/display.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_draw_pixel_dep,
        lh_math_range_dep,
        lh_math_multiply_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)
cnor_dev_display_dep = declare_dependency(
    link_with: cnor_dev_display_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_draw_pixel_dep,
        lh_math_range_dep.partial_dependency(links: true, link_args: true),
        lh_math_multiply_dep.partial_dependency(links: true, link_args: true),
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

cnor_dev_input_lib = static_library('cnor_dev_input',
    'src/cnor/dev/input/input.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep],
)
cnor_dev_input_dep = declare_dependency(
    link_with: cnor_dev_input_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep],
)

cnor_dev_input_wait_lib = static_library('cnor_dev_input_wait',
    'src/cnor/dev/input/wait/wait.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_scheduler_dep, lh_bool_dep, lh_null_dep, lh_size_dep],
)
cnor_dev_input_wait_dep = declare_dependency(
    link_with: cnor_dev_input_wait_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_scheduler_dep, lh_bool_dep, lh_null_dep, lh_size_dep],
)

cnor_dev_user_input_lib = static_library('cnor_dev_user_input',
    'src/cnor/dev/user/input.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, cnor_dev_input_dep, lh_numeric_fixed_dep],
)
cnor_dev_user_input_dep = declare_dependency(
    link_with: cnor_dev_user_input_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_core_headers_dep, cnor_dev_input_dep, lh_numeric_fixed_dep],
)

cnor_dev_user_display_lib = static_library('cnor_dev_user_display',
    'src/cnor/dev/user/display.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_user_memory_dep,
        cnor_dev_display_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_bit_endian_dep,
    ],
)
cnor_dev_user_display_dep = declare_dependency(
    link_with: cnor_dev_user_display_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_user_memory_dep,
        cnor_dev_display_dep,
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_bit_endian_dep,
    ],
)

cnor_dev_user_input_wait_lib = static_library('cnor_dev_user_input_wait',
    'src/cnor/dev/user/input/wait/wait.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_input_wait_dep, lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_dev_user_input_wait_dep = declare_dependency(
    link_with: cnor_dev_user_input_wait_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_dev_input_wait_dep, lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_dev_tests_exe = executable('cnor_dev_tests',
    'tests/src/cnor/dev.c',
    dependencies: [cnor_dev_binding_dep],
)

cnor_dev_display_tests_exe = executable('cnor_dev_display_tests',
    'tests/src/cnor/dev/display.c',
    dependencies: [cnor_dev_display_dep],
)

cnor_dev_input_wait_tests_exe = executable('cnor_dev_input_wait_tests',
    'tests/src/cnor/dev/input/wait.c',
    dependencies: [cnor_dev_user_input_wait_dep, cnor_dev_input_dep],
)

cnor_dev_user_tests_exe = executable('cnor_dev_user_tests',
    'tests/src/cnor/dev/user.c',
    dependencies: [cnor_dev_user_input_dep, cnor_dev_user_display_dep],
)

cnor_dev_input_tests_exe = executable('cnor_dev_input_tests',
    'tests/src/cnor/dev/input.c',
    dependencies: [cnor_dev_input_dep],
)

test('dev.lookup', cnor_dev_tests_exe, args: ['lookup'])
test('dev.resource', cnor_dev_tests_exe, args: ['resource'])
test('dev.descriptor', cnor_dev_tests_exe, args: ['descriptor'])
test('dev.preference', cnor_dev_tests_exe, args: ['preference'])
test('dev.fallback', cnor_dev_tests_exe, args: ['fallback'])
test('dev.unmatched', cnor_dev_tests_exe, args: ['unmatched'])
test('dev.ambiguous', cnor_dev_tests_exe, args: ['ambiguous'])
test('dev.invalid_driver', cnor_dev_tests_exe, args: ['invalid_driver'])
test('dev.probe_failure', cnor_dev_tests_exe, args: ['probe_failure'])
test('dev.remove_retry', cnor_dev_tests_exe, args: ['remove_retry'])
test('dev.instances', cnor_dev_tests_exe, args: ['instances'])
test('dev.recursive', cnor_dev_tests_exe, args: ['recursive'])
test('dev.display.region', cnor_dev_display_tests_exe, args: ['region'])
test('dev.display.absent', cnor_dev_display_tests_exe, args: ['absent'])
test('dev.display.invalid', cnor_dev_display_tests_exe, args: ['invalid'])
test('dev.display.bounds', cnor_dev_display_tests_exe, args: ['bounds'])
test('dev.display.extent', cnor_dev_display_tests_exe, args: ['extent'])
test('dev.display.overflow', cnor_dev_display_tests_exe, args: ['overflow'])
test('dev.display.format', cnor_dev_display_tests_exe, args: ['format'])
test('dev.display.failure', cnor_dev_display_tests_exe, args: ['failure'])
test('dev.input_wait.early', cnor_dev_input_wait_tests_exe, args: ['early'])
test('dev.input_wait.wake', cnor_dev_input_wait_tests_exe, args: ['wake'])
test('dev.input_wait.stale', cnor_dev_input_wait_tests_exe, args: ['stale'])
test('dev.input_wait.loss', cnor_dev_input_wait_tests_exe, args: ['loss'])
test('dev.input_wait.cancel', cnor_dev_input_wait_tests_exe, args: ['cancel'])
test('dev.input_wait.exclusive', cnor_dev_input_wait_tests_exe, args: ['exclusive'])
test('dev.input_wait.detach_retry', cnor_dev_input_wait_tests_exe, args: ['detach_retry'])
test('dev.user.cross_page', cnor_dev_user_tests_exe, args: ['cross_page'])
test('dev.user.foreign', cnor_dev_user_tests_exe, args: ['foreign'])
test('dev.user.bounds', cnor_dev_user_tests_exe, args: ['bounds'])
test('dev.user.fill', cnor_dev_user_tests_exe, args: ['fill'])
test('dev.user.input', cnor_dev_user_tests_exe, args: ['input'])
test('dev.input.invalid', cnor_dev_input_tests_exe, args: ['invalid'])
test('dev.input.empty', cnor_dev_input_tests_exe, args: ['empty'])
test('dev.input.fifo', cnor_dev_input_tests_exe, args: ['fifo'])
test('dev.input.loss', cnor_dev_input_tests_exe, args: ['loss'])
test('dev.input.independent', cnor_dev_input_tests_exe, args: ['independent'])

cnor_dev_flash_nor_lib = static_library('cnor_dev_flash_nor',
    'src/cnor/dev/flash/nor/nor.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)
cnor_dev_flash_nor_dep = declare_dependency(
    link_with: cnor_dev_flash_nor_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)

cnor_dev_xip_lib = static_library('cnor_dev_xip',
    'src/cnor/dev/xip/xip.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_math_pow2_dep, lh_math_align_dep, lh_bool_dep, lh_size_dep, lh_addr_dep],
)
cnor_dev_xip_dep = declare_dependency(
    link_with: cnor_dev_xip_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        lh_bool_dep,
        lh_size_dep,
        lh_addr_dep,
    ],
)

cnor_dev_flash_nor_tests_exe = executable('cnor_dev_flash_nor_tests',
    'tests/src/cnor/dev/flash/nor.c',
    dependencies: [cnor_dev_flash_nor_dep],
)
test('dev.flash_nor.read', cnor_dev_flash_nor_tests_exe, args: ['read'])
test('dev.flash_nor.bounds', cnor_dev_flash_nor_tests_exe, args: ['bounds'])
test('dev.flash_nor.invalid', cnor_dev_flash_nor_tests_exe, args: ['invalid'])
test('dev.flash_nor.failure', cnor_dev_flash_nor_tests_exe, args: ['failure'])

cnor_dev_xip_tests_exe = executable('cnor_dev_xip_tests',
    'tests/src/cnor/dev/xip.c',
    dependencies: [cnor_dev_xip_dep],
)
test('dev.xip.valid', cnor_dev_xip_tests_exe, args: ['valid'])
test('dev.xip.bounds', cnor_dev_xip_tests_exe, args: ['bounds'])
test('dev.xip.alignment', cnor_dev_xip_tests_exe, args: ['alignment'])
test('dev.xip.overflow', cnor_dev_xip_tests_exe, args: ['overflow'])
test('dev.xip.invalid', cnor_dev_xip_tests_exe, args: ['invalid'])
