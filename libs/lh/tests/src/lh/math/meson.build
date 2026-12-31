lh_math_tests_exe = executable('lh_math_tests',
    'test.c',
    dependencies: [
        lh_math_dep,
    ],
)

test('math.range_size', lh_math_tests_exe, args: ['range_size'])
test('math.range_u64', lh_math_tests_exe, args: ['range_u64'])
test('math.add', lh_math_tests_exe, args: ['add'])
test('math.multiply', lh_math_tests_exe, args: ['multiply'])
test('math.multiply_u64', lh_math_tests_exe, args: ['multiply_u64'])
test('math.align', lh_math_tests_exe, args: ['align'])
test('math.align_u64', lh_math_tests_exe, args: ['align_u64'])
test('math.shift', lh_math_tests_exe, args: ['shift'])
