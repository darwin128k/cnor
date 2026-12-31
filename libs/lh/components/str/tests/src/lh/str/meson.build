lh_str_tests_exe = executable('lh_str_tests',
    'test.c',
    dependencies: [
        lh_str_dep,
    ],
)

test('str.terminated', lh_str_tests_exe, args: ['terminated'])
test('str.equal', lh_str_tests_exe, args: ['equal'])
