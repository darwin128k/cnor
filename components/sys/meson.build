# Alternative Meson build of the CNOR sys project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_sys_module_image_read_file_lib = static_library('cnor_sys_module_image_read_file',
    'src/cnor/sys/module/image/file/read.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_vfs_dep, cnor_core_headers_dep],
)
cnor_sys_module_image_read_file_dep = declare_dependency(
    link_with: cnor_sys_module_image_read_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_vfs_dep, cnor_core_headers_dep],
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
    dependencies: [lh_dep, cnor_process_load_dep, cnor_fs_vfs_dep],
)
cnor_sys_process_load_file_dep = declare_dependency(
    link_with: cnor_sys_process_load_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_process_load_dep, cnor_fs_vfs_dep],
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
    dependencies: [cnor_sys_dev_catalog_file_dep, cnor_fs_ramdisk_dep, cnor_fs_extent_dep],
)

cnor_sys_module_runtime_tests_exe = executable('cnor_sys_module_runtime_tests',
    'tests/src/cnor/sys/module/runtime.c',
    dependencies: [
        cnor_sys_module_image_file_dep,
        cnor_sys_module_image_signed_file_dep,
        cnor_fs_ramdisk_dep,
        cnor_fs_extent_dep,
    ],
)

cnor_sys_user_file_tests_exe = executable('cnor_sys_user_file_tests',
    'tests/src/cnor/sys/user/file.c',
    dependencies: [cnor_sys_user_file_dep, cnor_fs_ramdisk_dep, cnor_fs_extent_dep],
)

cnor_sys_process_load_tests_exe = executable('cnor_sys_process_load_tests',
    'tests/src/cnor/sys/process/load.c',
    dependencies: [
        cnor_elf32_fixture_dep,
        cnor_process_load_dep,
        cnor_process_instance_dep,
        cnor_sys_process_load_file_dep,
        cnor_fs_ramdisk_dep,
        cnor_fs_extent_dep,
    ],
)

cnor_sys_user_directory_tests_exe = executable('cnor_sys_user_directory_tests',
    'tests/src/cnor/sys/user/directory.c',
    dependencies: [cnor_sys_user_directory_dep, cnor_fs_ramdisk_dep, cnor_fs_extent_dep],
)

cnor_sys_user_clock_tests_exe = executable('cnor_sys_user_clock_tests',
    'tests/src/cnor/sys/user/clock.c',
    dependencies: [cnor_sys_user_clock_dep],
)

cnor_sys_user_process_tests_exe = executable('cnor_sys_user_process_tests',
    'tests/src/cnor/sys/user/process.c',
    dependencies: [cnor_sys_user_process_dep],
)

test('sys.dev_catalog.selection', cnor_sys_dev_catalog_tests_exe, args: ['selection'])
test('sys.dev_catalog.signer', cnor_sys_dev_catalog_tests_exe, args: ['signer'])
test('sys.dev_catalog.identity', cnor_sys_dev_catalog_tests_exe, args: ['identity'])
test('sys.dev_catalog.signature', cnor_sys_dev_catalog_tests_exe, args: ['signature'])
test('sys.dev_catalog.no_stop', cnor_sys_dev_catalog_tests_exe, args: ['no_stop'])
test('sys.dev_catalog.source', cnor_sys_dev_catalog_tests_exe, args: ['source'])
test('sys.dev_catalog.missing_export', cnor_sys_dev_catalog_tests_exe, args: ['missing_export'])
test('sys.dev_catalog.mismatch', cnor_sys_dev_catalog_tests_exe, args: ['mismatch'])
test('sys.dev_catalog.probe', cnor_sys_dev_catalog_tests_exe, args: ['probe'])
test('sys.dev_catalog.lifecycle', cnor_sys_dev_catalog_tests_exe, args: ['lifecycle'])
test('sys.dev_catalog.remove_retry', cnor_sys_dev_catalog_tests_exe, args: ['remove_retry'])
test('sys.dev_catalog.external_lease', cnor_sys_dev_catalog_tests_exe, args: ['external_lease'])
test('sys.dev_catalog.release_retry', cnor_sys_dev_catalog_tests_exe, args: ['release_retry'])
test('sys.dev_catalog.file', cnor_sys_dev_catalog_tests_exe, args: ['file'])
test('sys.module_runtime.parse', cnor_sys_module_runtime_tests_exe, args: ['parse'])
test('sys.module_runtime.missing', cnor_sys_module_runtime_tests_exe, args: ['missing'])
test('sys.module_runtime.duplicate', cnor_sys_module_runtime_tests_exe, args: ['duplicate'])
test('sys.module_runtime.stage_fail', cnor_sys_module_runtime_tests_exe, args: ['stage_fail'])
test('sys.module_runtime.start_fail', cnor_sys_module_runtime_tests_exe, args: ['start_fail'])
test('sys.module_runtime.bad_backend', cnor_sys_module_runtime_tests_exe, args: ['bad_backend'])
test('sys.module_runtime.rollback_retry', cnor_sys_module_runtime_tests_exe, args: ['rollback_retry'])
test('sys.module_runtime.file', cnor_sys_module_runtime_tests_exe, args: ['file'])
test('sys.module_runtime.lifecycle', cnor_sys_module_runtime_tests_exe, args: ['lifecycle'])
test('sys.module_runtime.release_retry', cnor_sys_module_runtime_tests_exe, args: ['release_retry'])
test('sys.module_runtime.no_stop', cnor_sys_module_runtime_tests_exe, args: ['no_stop'])
test('sys.module_runtime.bound_parse', cnor_sys_module_runtime_tests_exe, args: ['bound_parse'])
test('sys.module_runtime.bound_mismatch', cnor_sys_module_runtime_tests_exe, args: ['bound_mismatch'])
test('sys.module_runtime.bound_missing', cnor_sys_module_runtime_tests_exe, args: ['bound_missing'])
test('sys.module_runtime.bound_invalid', cnor_sys_module_runtime_tests_exe, args: ['bound_invalid'])
test('sys.module_runtime.bound_rollback', cnor_sys_module_runtime_tests_exe, args: ['bound_rollback'])
test('sys.module_runtime.bound_lifecycle', cnor_sys_module_runtime_tests_exe, args: ['bound_lifecycle'])
test('sys.module_runtime.signed_malformed', cnor_sys_module_runtime_tests_exe, args: ['signed_malformed'])
test('sys.module_runtime.signed_tamper', cnor_sys_module_runtime_tests_exe, args: ['signed_tamper'])
test('sys.module_runtime.signed_incompatible', cnor_sys_module_runtime_tests_exe, args: ['signed_incompatible'])
test('sys.module_runtime.signed_lifecycle', cnor_sys_module_runtime_tests_exe, args: ['signed_lifecycle'])
test('sys.module_runtime.signed_file', cnor_sys_module_runtime_tests_exe, args: ['signed_file'])
test('sys.user_file.grant', cnor_sys_user_file_tests_exe, args: ['grant'])
test('sys.user_file.path', cnor_sys_user_file_tests_exe, args: ['path'])
test('sys.user_file.change', cnor_sys_user_file_tests_exe, args: ['change'])
test('sys.user_file.rename', cnor_sys_user_file_tests_exe, args: ['rename'])
test('sys.user_file.stale', cnor_sys_user_file_tests_exe, args: ['stale'])
test('sys.user_file.cleanup', cnor_sys_user_file_tests_exe, args: ['cleanup'])
test('sys.user_file.cleanup_retry', cnor_sys_user_file_tests_exe, args: ['cleanup_retry'])
test('sys.user_file.exhaustion', cnor_sys_user_file_tests_exe, args: ['exhaustion'])
test('sys.user_file.bounds', cnor_sys_user_file_tests_exe, args: ['bounds'])
test('sys.user_file.roundtrip', cnor_sys_user_file_tests_exe, args: ['roundtrip'])
test('sys.user_file.copy_retry', cnor_sys_user_file_tests_exe, args: ['copy_retry'])
test('sys.process_load.success', cnor_sys_process_load_tests_exe, args: ['success'])
test('sys.process_load.capacity', cnor_sys_process_load_tests_exe, args: ['capacity'])
test('sys.process_load.guard', cnor_sys_process_load_tests_exe, args: ['guard'])
test('sys.process_load.fill_failure', cnor_sys_process_load_tests_exe, args: ['fill_failure'])
test('sys.process_load.map_failure', cnor_sys_process_load_tests_exe, args: ['map_failure'])
test('sys.process_load.rollback_retry', cnor_sys_process_load_tests_exe, args: ['rollback_retry'])
test('sys.process_load.bad_file', cnor_sys_process_load_tests_exe, args: ['bad_file'])
test('sys.process_load.entry_alignment', cnor_sys_process_load_tests_exe, args: ['entry_alignment'])
test('sys.process_load.page_overlap', cnor_sys_process_load_tests_exe, args: ['page_overlap'])
test('sys.process_load.exhaustion', cnor_sys_process_load_tests_exe, args: ['exhaustion'])
test('sys.process_load.partial', cnor_sys_process_load_tests_exe, args: ['partial'])
test('sys.process_load.foreign_mapping', cnor_sys_process_load_tests_exe, args: ['foreign_mapping'])
test('sys.process_load.exit', cnor_sys_process_load_tests_exe, args: ['exit'])
test('sys.process_load.fault', cnor_sys_process_load_tests_exe, args: ['fault'])
test('sys.process_load.reclaim_retry', cnor_sys_process_load_tests_exe, args: ['reclaim_retry'])
test('sys.process_load.cancel_ready', cnor_sys_process_load_tests_exe, args: ['cancel_ready'])
test('sys.process_load.cancel_waiting', cnor_sys_process_load_tests_exe, args: ['cancel_waiting'])
test('sys.process_load.cancel_detach_retry', cnor_sys_process_load_tests_exe, args: ['cancel_detach_retry'])
test('sys.process_load.cancel_suspended', cnor_sys_process_load_tests_exe, args: ['cancel_suspended'])
test('sys.process_load.file_success', cnor_sys_process_load_tests_exe, args: ['file_success'])
test('sys.process_load.file_short', cnor_sys_process_load_tests_exe, args: ['file_short'])
test('sys.process_load.file_capacity', cnor_sys_process_load_tests_exe, args: ['file_capacity'])
test('sys.process_load.file_eof', cnor_sys_process_load_tests_exe, args: ['file_eof'])
test('sys.process_load.file_bad', cnor_sys_process_load_tests_exe, args: ['file_bad'])
test('sys.user_process.run', cnor_sys_user_process_tests_exe, args: ['run'])
test('sys.user_process.rights', cnor_sys_user_process_tests_exe, args: ['rights'])
test('sys.user_process.token', cnor_sys_user_process_tests_exe, args: ['token'])
test('sys.user_process.wait', cnor_sys_user_process_tests_exe, args: ['wait'])
test('sys.user_process.blocked', cnor_sys_user_process_tests_exe, args: ['blocked'])
test('sys.user_process.fault', cnor_sys_user_process_tests_exe, args: ['fault'])
test('sys.user_process.failed', cnor_sys_user_process_tests_exe, args: ['failed'])
test('sys.user_process.cancelled', cnor_sys_user_process_tests_exe, args: ['cancelled'])
test('sys.user_process.full', cnor_sys_user_process_tests_exe, args: ['full'])
test('sys.user_process.orphan', cnor_sys_user_process_tests_exe, args: ['orphan'])
test('sys.user_process.nested', cnor_sys_user_process_tests_exe, args: ['nested'])
test('sys.user_process.orphan_retry', cnor_sys_user_process_tests_exe, args: ['orphan_retry'])
test('sys.user_process.reap_retry', cnor_sys_user_process_tests_exe, args: ['reap_retry'])
test('sys.user_process.busy', cnor_sys_user_process_tests_exe, args: ['busy'])
test('sys.user_process.exhaustion', cnor_sys_user_process_tests_exe, args: ['exhaustion'])
test('sys.user_process.argument', cnor_sys_user_process_tests_exe, args: ['argument'])
test('sys.user_directory.list', cnor_sys_user_directory_tests_exe, args: ['list'])
test('sys.user_directory.end', cnor_sys_user_directory_tests_exe, args: ['end'])
test('sys.user_directory.rights', cnor_sys_user_directory_tests_exe, args: ['rights'])
test('sys.user_directory.below', cnor_sys_user_directory_tests_exe, args: ['below'])
test('sys.user_directory.bounds', cnor_sys_user_directory_tests_exe, args: ['bounds'])
test('sys.user_directory.invalid', cnor_sys_user_directory_tests_exe, args: ['invalid'])
test('sys.user_clock.now', cnor_sys_user_clock_tests_exe, args: ['now'])
test('sys.user_clock.refuse', cnor_sys_user_clock_tests_exe, args: ['refuse'])
test('sys.user_clock.invalid', cnor_sys_user_clock_tests_exe, args: ['invalid'])
