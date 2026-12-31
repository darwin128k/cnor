lh_text_utf8_tests_exe = executable('lh_text_utf8_tests',
    'test.c',
    dependencies: [
        lh_text_utf8_dep,
    ],
)

test('text_utf8.vectors', lh_text_utf8_tests_exe, args: ['vectors'])
test('text_utf8.malformed', lh_text_utf8_tests_exe, args: ['malformed'])
test('text_utf8.bounds', lh_text_utf8_tests_exe, args: ['bounds'])
test('text_utf8.roundtrip', lh_text_utf8_tests_exe, args: ['roundtrip'])
