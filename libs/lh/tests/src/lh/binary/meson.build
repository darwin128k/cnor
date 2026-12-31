lh_binary_tests_exe = executable('lh_binary_tests',
    'test.c',
    dependencies: [
        lh_binary_dep,
    ],
)

test('binary.read_le', lh_binary_tests_exe, args: ['read_le'])
test('binary.read_be', lh_binary_tests_exe, args: ['read_be'])
test('binary.write_le', lh_binary_tests_exe, args: ['write_le'])
test('binary.write_be', lh_binary_tests_exe, args: ['write_be'])
test('binary.limits', lh_binary_tests_exe, args: ['limits'])
