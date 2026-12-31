lh_memory_bytes_tests_exe = executable('lh_memory_bytes_tests',
    'test.c',
    dependencies: [
        lh_memory_bytes_dep,
    ],
)

test('memory_bytes.copy', lh_memory_bytes_tests_exe, args: ['copy'])
test('memory_bytes.fill', lh_memory_bytes_tests_exe, args: ['fill'])
test('memory_bytes.zero', lh_memory_bytes_tests_exe, args: ['zero'])
test('memory_bytes.equal', lh_memory_bytes_tests_exe, args: ['equal'])
test('memory_bytes.equal_edges', lh_memory_bytes_tests_exe, args: ['equal_edges'])
test('memory_bytes.empty', lh_memory_bytes_tests_exe, args: ['empty'])
