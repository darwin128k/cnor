lh_str_utf8_tests_exe = executable('lh_str_utf8_tests',
    'test.c',
    dependencies: [
        lh_str_utf8_dep,
    ],
)

test('str.utf8.vectors', lh_str_utf8_tests_exe, args: ['vectors'])
test('str.utf8.malformed', lh_str_utf8_tests_exe, args: ['malformed'])
test('str.utf8.bounds', lh_str_utf8_tests_exe, args: ['bounds'])
test('str.utf8.roundtrip', lh_str_utf8_tests_exe, args: ['roundtrip'])
