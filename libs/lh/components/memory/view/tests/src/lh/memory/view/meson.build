lh_memory_view_tests_exe = executable('lh_memory_view_tests',
    'test.c',
    dependencies: [
        lh_memory_view_dep,
    ],
)

test('memory_view.read', lh_memory_view_tests_exe, args: ['read'])
test('memory_view.write', lh_memory_view_tests_exe, args: ['write'])
test('memory_view.empty', lh_memory_view_tests_exe, args: ['empty'])
