# Alternative Meson build of the CNOR common project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_bytes_lib = static_library('cnor_bytes',
    'src/cnor/bytes/bytes.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_bytes_dep = declare_dependency(
    link_with: cnor_bytes_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_bytes_tests_exe = executable('cnor_bytes_tests',
    'tests/src/cnor/bytes.c',
    dependencies: [cnor_bytes_dep],
)
test('bytes.zero', cnor_bytes_tests_exe, args: ['zero'])
test('bytes.empty', cnor_bytes_tests_exe, args: ['empty'])

cnor_str_lib = static_library('cnor_str',
    'src/cnor/str/str.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_str_dep = declare_dependency(
    link_with: cnor_str_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_str_tests_exe = executable('cnor_str_tests',
    'tests/src/cnor/str.c',
    dependencies: [cnor_str_dep],
)
test('str.terminated', cnor_str_tests_exe, args: ['terminated'])
test('str.equal', cnor_str_tests_exe, args: ['equal'])

cnor_math_add_lib = static_library('cnor_math_add',
    'src/cnor/math/add/add.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_math_add_dep = declare_dependency(
    link_with: cnor_math_add_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_math_add_tests_exe = executable('cnor_math_add_tests',
    'tests/src/cnor/math/add.c',
    dependencies: [cnor_math_add_dep],
)
test('math.add', cnor_math_add_tests_exe, args: ['add'])

cnor_math_multiply_lib = static_library('cnor_math_multiply',
    'src/cnor/math/multiply/multiply.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_math_multiply_dep = declare_dependency(
    link_with: cnor_math_multiply_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_math_multiply_tests_exe = executable('cnor_math_multiply_tests',
    'tests/src/cnor/math/multiply.c',
    dependencies: [cnor_math_multiply_dep],
)
test('math.multiply', cnor_math_multiply_tests_exe, args: ['multiply'])
test('math.multiply_u64', cnor_math_multiply_tests_exe, args: ['multiply_u64'])

cnor_math_range_lib = static_library('cnor_math_range',
    'src/cnor/math/range/range.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_math_range_dep = declare_dependency(
    link_with: cnor_math_range_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_math_range_tests_exe = executable('cnor_math_range_tests',
    'tests/src/cnor/math/range.c',
    dependencies: [cnor_math_range_dep],
)
test('math.range_size', cnor_math_range_tests_exe, args: ['range_size'])
test('math.range_u64', cnor_math_range_tests_exe, args: ['range_u64'])
