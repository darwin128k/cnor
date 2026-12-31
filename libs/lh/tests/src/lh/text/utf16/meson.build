lh_text_utf16_tests_exe = executable('lh_text_utf16_tests',
    'test.c',
    dependencies: [
        lh_text_utf16_dep,
    ],
)

test('text_utf16.vectors', lh_text_utf16_tests_exe, args: ['vectors'])
test('text_utf16.malformed', lh_text_utf16_tests_exe, args: ['malformed'])
test('text_utf16.bounds', lh_text_utf16_tests_exe, args: ['bounds'])
test('text_utf16.roundtrip', lh_text_utf16_tests_exe, args: ['roundtrip'])
test('text_utf16.transcode', lh_text_utf16_tests_exe, args: ['transcode'])
