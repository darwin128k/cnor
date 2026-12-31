lh_text_tests_exe = executable('lh_text_tests',
    'test.c',
    dependencies: [
        lh_text_dep,
    ],
)

test('text.terminated', lh_text_tests_exe, args: ['terminated'])
test('text.equal', lh_text_tests_exe, args: ['equal'])
