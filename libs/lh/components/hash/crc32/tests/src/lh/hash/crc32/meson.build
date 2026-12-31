lh_hash_crc32_tests_exe = executable('lh_hash_crc32_tests',
    'test.c',
    dependencies: [
        lh_hash_crc32_dep,
    ],
)

test('hash.crc32.vector', lh_hash_crc32_tests_exe, args: ['vector'])
test('hash.crc32.empty', lh_hash_crc32_tests_exe, args: ['empty'])
test('hash.crc32.incremental', lh_hash_crc32_tests_exe, args: ['incremental'])
test('hash.crc32.detects', lh_hash_crc32_tests_exe, args: ['detects'])
test('hash.crc32.null', lh_hash_crc32_tests_exe, args: ['null'])
