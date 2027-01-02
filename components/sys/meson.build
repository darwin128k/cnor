# Alternative Meson build of the CNOR sys project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_sys_module_image_read_file_lib = static_library('cnor_sys_module_image_read_file',
    'src/cnor/sys/module/image/file/read.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_vfs_read_dep, cnor_core_headers_dep],
)
cnor_sys_module_image_read_file_dep = declare_dependency(
    link_with: cnor_sys_module_image_read_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_vfs_read_dep, cnor_core_headers_dep],
)

cnor_sys_dev_catalog_file_lib = static_library('cnor_sys_dev_catalog_file',
    'src/cnor/sys/dev/catalog/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_device_catalog_dep, cnor_sys_module_image_read_file_dep],
)
cnor_sys_dev_catalog_file_dep = declare_dependency(
    link_with: cnor_sys_dev_catalog_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_device_catalog_dep, cnor_sys_module_image_read_file_dep],
)

cnor_sys_process_load_file_lib = static_library('cnor_sys_process_load_file',
    'src/cnor/sys/process/load/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_process_load_dep, cnor_fs_vfs_read_dep],
)
cnor_sys_process_load_file_dep = declare_dependency(
    link_with: cnor_sys_process_load_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_process_load_dep, cnor_fs_vfs_read_dep],
)

cnor_sys_user_path_lib = static_library('cnor_sys_user_path',
    'src/cnor/sys/user/path/path.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_sys_user_path_dep = declare_dependency(
    link_with: cnor_sys_user_path_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_sys_user_file_lib = static_library('cnor_sys_user_file',
    'src/cnor/sys/user/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_sys_user_path_dep,
        cnor_user_memory_string_dep,
        cnor_fs_vfs_dep,
        cnor_fs_path_dep,
    ],
)
cnor_sys_user_file_dep = declare_dependency(
    link_with: cnor_sys_user_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_sys_user_path_dep,
        cnor_user_memory_string_dep,
        cnor_fs_vfs_dep,
        cnor_fs_path_dep,
    ],
)

cnor_sys_process_launch_lib = static_library('cnor_sys_process_launch',
    'src/cnor/sys/process/launch/launch.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_process_instance_dep, cnor_scheduler_dep],
)
cnor_sys_process_launch_dep = declare_dependency(
    link_with: cnor_sys_process_launch_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_process_instance_dep, cnor_scheduler_dep],
)

cnor_sys_user_process_lib = static_library('cnor_sys_user_process',
    'src/cnor/sys/user/process/process.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_sys_process_launch_dep, cnor_user_memory_string_dep, cnor_fs_path_dep],
)
cnor_sys_user_process_dep = declare_dependency(
    link_with: cnor_sys_user_process_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_sys_process_launch_dep, cnor_user_memory_string_dep, cnor_fs_path_dep],
)

cnor_sys_user_datetime_lib = static_library('cnor_sys_user_datetime',
    'src/cnor/sys/user/datetime/datetime.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_sys_user_datetime_dep = declare_dependency(
    link_with: cnor_sys_user_datetime_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_sys_user_clock_lib = static_library('cnor_sys_user_clock',
    'src/cnor/sys/user/clock/clock.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_headers_dep, cnor_user_memory_dep, cnor_sys_user_datetime_dep],
)
cnor_sys_user_clock_dep = declare_dependency(
    link_with: cnor_sys_user_clock_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_headers_dep, cnor_user_memory_dep, cnor_sys_user_datetime_dep],
)

cnor_sys_user_directory_lib = static_library('cnor_sys_user_directory',
    'src/cnor/sys/user/directory/directory.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_sys_user_datetime_dep, cnor_sys_user_path_dep, cnor_user_memory_string_dep, cnor_fs_vfs_dep, cnor_fs_path_dep],
)
cnor_sys_user_directory_dep = declare_dependency(
    link_with: cnor_sys_user_directory_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_sys_user_datetime_dep, cnor_sys_user_path_dep, cnor_user_memory_string_dep, cnor_fs_vfs_dep, cnor_fs_path_dep],
)

cnor_sys_module_image_file_lib = static_library('cnor_sys_module_image_file',
    'src/cnor/sys/module/image/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_dep, cnor_sys_module_image_read_file_dep],
)
cnor_sys_module_image_file_dep = declare_dependency(
    link_with: cnor_sys_module_image_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_dep, cnor_sys_module_image_read_file_dep],
)

cnor_sys_module_image_signed_file_lib = static_library('cnor_sys_module_image_signed_file',
    'src/cnor/sys/module/image/signed/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_signed_dep, cnor_sys_module_image_read_file_dep],
)
cnor_sys_module_image_signed_file_dep = declare_dependency(
    link_with: cnor_sys_module_image_signed_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_module_image_signed_dep, cnor_sys_module_image_read_file_dep],
)

cnor_sys_dev_catalog_tests_exe = executable('cnor_sys_dev_catalog_tests',
    'tests/src/cnor/sys/dev/catalog.c',
    dependencies: [cnor_test_dep, cnor_sys_dev_catalog_file_dep, cnor_fs_ramdisk_dep, cnor_fs_extent_dep],
)
test('cnor_sys_dev_catalog_tests', cnor_sys_dev_catalog_tests_exe)

cnor_sys_module_runtime_tests_exe = executable('cnor_sys_module_runtime_tests',
    'tests/src/cnor/sys/module/runtime.c',
    dependencies: [
        cnor_test_dep,
        cnor_sys_module_image_file_dep,
        cnor_sys_module_image_signed_file_dep,
        cnor_fs_ramdisk_dep,
        cnor_fs_extent_dep,
    ],
)
test('cnor_sys_module_runtime_tests', cnor_sys_module_runtime_tests_exe)

cnor_sys_user_file_tests_exe = executable('cnor_sys_user_file_tests',
    'tests/src/cnor/sys/user/file.c',
    dependencies: [cnor_test_dep, cnor_sys_user_file_dep, cnor_fs_ramdisk_dep, cnor_fs_extent_dep],
)
test('cnor_sys_user_file_tests', cnor_sys_user_file_tests_exe)

cnor_sys_process_load_tests_exe = executable('cnor_sys_process_load_tests',
    'tests/src/cnor/sys/process/load.c',
    dependencies: [
        cnor_test_dep,
        cnor_elf32_fixture_dep,
        cnor_process_load_dep,
        cnor_process_instance_dep,
        cnor_sys_process_load_file_dep,
        cnor_fs_ramdisk_dep,
        cnor_fs_extent_dep,
    ],
)
test('cnor_sys_process_load_tests', cnor_sys_process_load_tests_exe)

cnor_sys_user_directory_tests_exe = executable('cnor_sys_user_directory_tests',
    'tests/src/cnor/sys/user/directory.c',
    dependencies: [cnor_test_dep, cnor_sys_user_directory_dep, cnor_fs_ramdisk_dep, cnor_fs_extent_dep],
)
test('cnor_sys_user_directory_tests', cnor_sys_user_directory_tests_exe)

cnor_sys_user_clock_tests_exe = executable('cnor_sys_user_clock_tests',
    'tests/src/cnor/sys/user/clock.c',
    dependencies: [cnor_test_dep, cnor_sys_user_clock_dep],
)
test('cnor_sys_user_clock_tests', cnor_sys_user_clock_tests_exe)

cnor_sys_user_process_tests_exe = executable('cnor_sys_user_process_tests',
    'tests/src/cnor/sys/user/process.c',
    dependencies: [cnor_test_dep, cnor_sys_user_process_dep],
)
test('cnor_sys_user_process_tests', cnor_sys_user_process_tests_exe)
