lh_str_utf16_tests_exe = executable('lh_str_utf16_tests',
    'test.c',
    dependencies: [
        lh_str_utf16_dep,
    ],
)

test('str.utf16.vectors', lh_str_utf16_tests_exe, args: ['vectors'])
test('str.utf16.malformed', lh_str_utf16_tests_exe, args: ['malformed'])
test('str.utf16.bounds', lh_str_utf16_tests_exe, args: ['bounds'])
test('str.utf16.roundtrip', lh_str_utf16_tests_exe, args: ['roundtrip'])
test('str.utf16.transcode', lh_str_utf16_tests_exe, args: ['transcode'])
