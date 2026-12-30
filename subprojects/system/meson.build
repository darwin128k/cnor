# Alternative Meson build of the CNOR system project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')
cnor_inc_foundation_tests_src_cnor_elf32 = include_directories('../foundation/tests/src/cnor/elf32')

cnor_module_image_read_file_lib = static_library('cnor_module_image_read_file',
    'src/cnor/module/image/file/read.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_vfs_dep, cnor_core_headers_dep],
)
cnor_module_image_read_file_dep = declare_dependency(
    link_with: cnor_module_image_read_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_vfs_dep, cnor_core_headers_dep],
)

cnor_device_catalog_file_lib = static_library('cnor_device_catalog_file',
    'src/cnor/device/catalog/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_device_catalog_dep, cnor_module_image_read_file_dep],
)
cnor_device_catalog_file_dep = declare_dependency(
    link_with: cnor_device_catalog_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_device_catalog_dep, cnor_module_image_read_file_dep],
)

cnor_process_load_file_lib = static_library('cnor_process_load_file',
    'src/cnor/process/load/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_process_load_dep, cnor_vfs_dep],
)
cnor_process_load_file_dep = declare_dependency(
    link_with: cnor_process_load_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_process_load_dep, cnor_vfs_dep],
)

cnor_user_file_lib = static_library('cnor_user_file',
    'src/cnor/user/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
        cnor_user_memory_dep,
        cnor_vfs_dep,
        cnor_fs_path_dep,
        cnor_text_dep,
        cnor_binary_dep,
    ],
)
cnor_user_file_dep = declare_dependency(
    link_with: cnor_user_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
        cnor_user_memory_dep,
        cnor_vfs_dep,
        cnor_fs_path_dep,
        cnor_text_dep,
        cnor_binary_dep,
    ],
)

cnor_module_image_file_lib = static_library('cnor_module_image_file',
    'src/cnor/module/image/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_module_image_dep, cnor_module_image_read_file_dep],
)
cnor_module_image_file_dep = declare_dependency(
    link_with: cnor_module_image_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep, cnor_module_image_dep, cnor_module_image_read_file_dep],
)

cnor_module_image_signed_file_lib = static_library('cnor_module_image_signed_file',
    'src/cnor/module/image/signed/file/file.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
        cnor_module_image_signed_dep,
        cnor_module_image_read_file_dep,
    ],
)
cnor_module_image_signed_file_dep = declare_dependency(
    link_with: cnor_module_image_signed_file_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
        cnor_module_image_signed_dep,
        cnor_module_image_read_file_dep,
    ],
)

cnor_device_catalog_tests_exe = executable('cnor_device_catalog_tests',
    'tests/src/cnor/device/catalog.c',
    dependencies: [cnor_device_catalog_file_dep, cnor_ramdisk_dep, cnor_extent_dep],
)

cnor_module_runtime_tests_exe = executable('cnor_module_runtime_tests',
    'tests/src/cnor/module/runtime.c',
    dependencies: [
        cnor_module_image_file_dep,
        cnor_module_image_signed_file_dep,
        cnor_ramdisk_dep,
        cnor_extent_dep,
    ],
)

cnor_user_file_tests_exe = executable('cnor_user_file_tests',
    'tests/src/cnor/user/file.c',
    dependencies: [cnor_user_file_dep, cnor_ramdisk_dep, cnor_extent_dep],
)

cnor_process_load_tests_exe = executable('cnor_process_load_tests',
    'tests/src/cnor/process/load.c', '../foundation/tests/src/cnor/elf32/fixture.c',
    include_directories: [cnor_inc_foundation_tests_src_cnor_elf32],
    dependencies: [
        cnor_process_load_dep,
        cnor_process_instance_dep,
        cnor_process_load_file_dep,
        cnor_ramdisk_dep,
        cnor_extent_dep,
    ],
)

test('device_catalog.selection', cnor_device_catalog_tests_exe, args: ['selection'])
test('device_catalog.signer', cnor_device_catalog_tests_exe, args: ['signer'])
test('device_catalog.identity', cnor_device_catalog_tests_exe, args: ['identity'])
test('device_catalog.signature', cnor_device_catalog_tests_exe, args: ['signature'])
test('device_catalog.no_stop', cnor_device_catalog_tests_exe, args: ['no_stop'])
test('device_catalog.source', cnor_device_catalog_tests_exe, args: ['source'])
test('device_catalog.missing_export', cnor_device_catalog_tests_exe, args: ['missing_export'])
test('device_catalog.mismatch', cnor_device_catalog_tests_exe, args: ['mismatch'])
test('device_catalog.probe', cnor_device_catalog_tests_exe, args: ['probe'])
test('device_catalog.lifecycle', cnor_device_catalog_tests_exe, args: ['lifecycle'])
test('device_catalog.remove_retry', cnor_device_catalog_tests_exe, args: ['remove_retry'])
test('device_catalog.external_lease', cnor_device_catalog_tests_exe, args: ['external_lease'])
test('device_catalog.release_retry', cnor_device_catalog_tests_exe, args: ['release_retry'])
test('device_catalog.file', cnor_device_catalog_tests_exe, args: ['file'])
test('module_runtime.parse', cnor_module_runtime_tests_exe, args: ['parse'])
test('module_runtime.missing', cnor_module_runtime_tests_exe, args: ['missing'])
test('module_runtime.duplicate', cnor_module_runtime_tests_exe, args: ['duplicate'])
test('module_runtime.stage_fail', cnor_module_runtime_tests_exe, args: ['stage_fail'])
test('module_runtime.start_fail', cnor_module_runtime_tests_exe, args: ['start_fail'])
test('module_runtime.bad_backend', cnor_module_runtime_tests_exe, args: ['bad_backend'])
test('module_runtime.rollback_retry', cnor_module_runtime_tests_exe, args: ['rollback_retry'])
test('module_runtime.file', cnor_module_runtime_tests_exe, args: ['file'])
test('module_runtime.lifecycle', cnor_module_runtime_tests_exe, args: ['lifecycle'])
test('module_runtime.release_retry', cnor_module_runtime_tests_exe, args: ['release_retry'])
test('module_runtime.no_stop', cnor_module_runtime_tests_exe, args: ['no_stop'])
test('module_runtime.bound_parse', cnor_module_runtime_tests_exe, args: ['bound_parse'])
test('module_runtime.bound_mismatch', cnor_module_runtime_tests_exe, args: ['bound_mismatch'])
test('module_runtime.bound_missing', cnor_module_runtime_tests_exe, args: ['bound_missing'])
test('module_runtime.bound_invalid', cnor_module_runtime_tests_exe, args: ['bound_invalid'])
test('module_runtime.bound_rollback', cnor_module_runtime_tests_exe, args: ['bound_rollback'])
test('module_runtime.bound_lifecycle', cnor_module_runtime_tests_exe, args: ['bound_lifecycle'])
test('module_runtime.signed_malformed', cnor_module_runtime_tests_exe, args: ['signed_malformed'])
test('module_runtime.signed_tamper', cnor_module_runtime_tests_exe, args: ['signed_tamper'])
test('module_runtime.signed_incompatible', cnor_module_runtime_tests_exe, args: ['signed_incompatible'])
test('module_runtime.signed_lifecycle', cnor_module_runtime_tests_exe, args: ['signed_lifecycle'])
test('module_runtime.signed_file', cnor_module_runtime_tests_exe, args: ['signed_file'])
test('user_file.grant', cnor_user_file_tests_exe, args: ['grant'])
test('user_file.path', cnor_user_file_tests_exe, args: ['path'])
test('user_file.stale', cnor_user_file_tests_exe, args: ['stale'])
test('user_file.cleanup', cnor_user_file_tests_exe, args: ['cleanup'])
test('user_file.cleanup_retry', cnor_user_file_tests_exe, args: ['cleanup_retry'])
test('user_file.exhaustion', cnor_user_file_tests_exe, args: ['exhaustion'])
test('user_file.bounds', cnor_user_file_tests_exe, args: ['bounds'])
test('user_file.roundtrip', cnor_user_file_tests_exe, args: ['roundtrip'])
test('user_file.copy_retry', cnor_user_file_tests_exe, args: ['copy_retry'])
test('process_load.success', cnor_process_load_tests_exe, args: ['success'])
test('process_load.capacity', cnor_process_load_tests_exe, args: ['capacity'])
test('process_load.guard', cnor_process_load_tests_exe, args: ['guard'])
test('process_load.fill_failure', cnor_process_load_tests_exe, args: ['fill_failure'])
test('process_load.map_failure', cnor_process_load_tests_exe, args: ['map_failure'])
test('process_load.rollback_retry', cnor_process_load_tests_exe, args: ['rollback_retry'])
test('process_load.bad_file', cnor_process_load_tests_exe, args: ['bad_file'])
test('process_load.entry_alignment', cnor_process_load_tests_exe, args: ['entry_alignment'])
test('process_load.page_overlap', cnor_process_load_tests_exe, args: ['page_overlap'])
test('process_load.exhaustion', cnor_process_load_tests_exe, args: ['exhaustion'])
test('process_load.partial', cnor_process_load_tests_exe, args: ['partial'])
test('process_load.foreign_mapping', cnor_process_load_tests_exe, args: ['foreign_mapping'])
test('process_load.exit', cnor_process_load_tests_exe, args: ['exit'])
test('process_load.fault', cnor_process_load_tests_exe, args: ['fault'])
test('process_load.reclaim_retry', cnor_process_load_tests_exe, args: ['reclaim_retry'])
test('process_load.cancel_ready', cnor_process_load_tests_exe, args: ['cancel_ready'])
test('process_load.cancel_waiting', cnor_process_load_tests_exe, args: ['cancel_waiting'])
test('process_load.cancel_detach_retry', cnor_process_load_tests_exe, args: ['cancel_detach_retry'])
test('process_load.cancel_suspended', cnor_process_load_tests_exe, args: ['cancel_suspended'])
test('process_load.file_success', cnor_process_load_tests_exe, args: ['file_success'])
test('process_load.file_short', cnor_process_load_tests_exe, args: ['file_short'])
test('process_load.file_capacity', cnor_process_load_tests_exe, args: ['file_capacity'])
test('process_load.file_eof', cnor_process_load_tests_exe, args: ['file_eof'])
test('process_load.file_bad', cnor_process_load_tests_exe, args: ['file_bad'])
