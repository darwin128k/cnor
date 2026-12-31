# Alternative Meson build of the CNOR runtime project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_module_runtime_lib = static_library('cnor_module_runtime',
    'src/cnor/module/runtime/runtime.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_dep,
        cnor_service_dep,
        lh_text_dep,
    ],
)
cnor_module_runtime_dep = declare_dependency(
    link_with: cnor_module_runtime_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_dep,
        cnor_service_dep,
        lh_text_dep,
    ],
)

cnor_module_image_lib = static_library('cnor_module_image',
    'src/cnor/module/image/parse.c', 'src/cnor/module/image/image.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep,
        lh_math_align_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_runtime_dep,
        lh_bit_endian_dep,
        lh_memory_bytes_dep,
    ],
)
cnor_module_image_dep = declare_dependency(
    link_with: cnor_module_image_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_runtime_dep,
        lh_bit_endian_dep,
        lh_memory_bytes_dep,
    ],
)

cnor_module_image_signed_lib = static_library('cnor_module_image_signed',
    'src/cnor/module/image/signed/signed.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_image_dep,
        lh_bit_endian_dep,
    ],
)
cnor_module_image_signed_dep = declare_dependency(
    link_with: cnor_module_image_signed_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_image_dep,
        lh_bit_endian_dep,
    ],
)

cnor_module_resolver_lib = static_library('cnor_module_resolver',
    'src/cnor/module/resolver/resolver.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep,
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_image_signed_dep,
    ],
)
cnor_module_resolver_dep = declare_dependency(
    link_with: cnor_module_resolver_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_image_signed_dep,
    ],
)

cnor_device_catalog_lib = static_library('cnor_device_catalog',
    'src/cnor/device/catalog/catalog.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_dev_binding_dep,
        cnor_module_image_signed_dep,
        cnor_module_resolver_dep,
    ],
)
cnor_device_catalog_dep = declare_dependency(
    link_with: cnor_device_catalog_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_config_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_dev_binding_dep,
        cnor_module_image_signed_dep,
        cnor_module_resolver_dep,
    ],
)

cnor_module_arena_lib = static_library('cnor_module_arena',
    'src/cnor/module/arena/arena.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        lh_memory_bytes_dep,
        lh_memory_view_dep,
    ],
)
cnor_module_arena_dep = declare_dependency(
    link_with: cnor_module_arena_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        lh_memory_bytes_dep,
        lh_memory_view_dep,
    ],
)

cnor_module_arena_pool_lib = static_library('cnor_module_arena_pool',
    'src/cnor/module/arena/pool/pool.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_arena_dep,
    ],
)
cnor_module_arena_pool_dep = declare_dependency(
    link_with: cnor_module_arena_pool_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_bool_dep,
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_addr_dep,
        cnor_module_arena_dep,
    ],
)

cnor_module_arena_tests_exe = executable('cnor_module_arena_tests',
    'tests/src/cnor/module/arena.c',
    dependencies: [cnor_module_arena_dep],
)

cnor_module_pool_tests_exe = executable('cnor_module_pool_tests',
    'tests/src/cnor/module/pool.c',
    dependencies: [cnor_module_arena_pool_dep],
)

cnor_module_resolver_tests_exe = executable('cnor_module_resolver_tests',
    'tests/src/cnor/module/resolver.c',
    dependencies: [cnor_module_resolver_dep],
)

test('module_arena.strength', cnor_module_arena_tests_exe, args: ['strength'])
test('module_arena.init_failure', cnor_module_arena_tests_exe, args: ['init_failure'])
test('module_arena.bounds', cnor_module_arena_tests_exe, args: ['bounds'])
test('module_arena.seal_failure', cnor_module_arena_tests_exe, args: ['seal_failure'])
test('module_arena.lifecycle', cnor_module_arena_tests_exe, args: ['lifecycle'])
test('module_arena.release_retry', cnor_module_arena_tests_exe, args: ['release_retry'])
test('module_pool.invalid', cnor_module_pool_tests_exe, args: ['invalid'])
test('module_pool.independent', cnor_module_pool_tests_exe, args: ['independent'])
test('module_pool.policy', cnor_module_pool_tests_exe, args: ['policy'])
test('module_pool.identity', cnor_module_pool_tests_exe, args: ['identity'])
test('module_pool.init_failure', cnor_module_pool_tests_exe, args: ['init_failure'])
test('module_pool.stage_failure', cnor_module_pool_tests_exe, args: ['stage_failure'])
test('module_pool.release_retry', cnor_module_pool_tests_exe, args: ['release_retry'])
test('module_resolver.order', cnor_module_resolver_tests_exe, args: ['order'])
test('module_resolver.cycle', cnor_module_resolver_tests_exe, args: ['cycle'])
test('module_resolver.missing', cnor_module_resolver_tests_exe, args: ['missing'])
test('module_resolver.capacity', cnor_module_resolver_tests_exe, args: ['capacity'])
test('module_resolver.runtime_capacity', cnor_module_resolver_tests_exe, args: ['runtime_capacity'])
test('module_resolver.duplicate', cnor_module_resolver_tests_exe, args: ['duplicate'])
test('module_resolver.import', cnor_module_resolver_tests_exe, args: ['import'])
test('module_resolver.version', cnor_module_resolver_tests_exe, args: ['version'])
test('module_resolver.borrowed', cnor_module_resolver_tests_exe, args: ['borrowed'])
test('module_resolver.borrowed_failure', cnor_module_resolver_tests_exe, args: ['borrowed_failure'])
test('module_resolver.borrowed_version', cnor_module_resolver_tests_exe, args: ['borrowed_version'])
test('module_resolver.root_busy', cnor_module_resolver_tests_exe, args: ['root_busy'])
test('module_resolver.start_failure', cnor_module_resolver_tests_exe, args: ['start_failure'])
test('module_resolver.lease_retry', cnor_module_resolver_tests_exe, args: ['lease_retry'])
test('module_resolver.reuse', cnor_module_resolver_tests_exe, args: ['reuse'])
test('module_resolver.signed_chain', cnor_module_resolver_tests_exe, args: ['signed_chain'])
test('module_resolver.signed_key', cnor_module_resolver_tests_exe, args: ['signed_key'])
test('module_resolver.signed_graph', cnor_module_resolver_tests_exe, args: ['signed_graph'])
test('module_resolver.signed_tamper', cnor_module_resolver_tests_exe, args: ['signed_tamper'])
test('module_resolver.signed_missing_source', cnor_module_resolver_tests_exe, args: ['signed_missing_source'])
test('module_resolver.signed_release_retry', cnor_module_resolver_tests_exe, args: ['signed_release_retry'])
test('module_resolver.signed_rollback_retry', cnor_module_resolver_tests_exe, args: ['signed_rollback_retry'])
