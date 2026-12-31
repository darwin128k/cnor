lh_checksum_crc32_tests_exe = executable('lh_checksum_crc32_tests',
    'test.c',
    dependencies: [
        lh_checksum_crc32_dep,
    ],
)

test('checksum_crc32.vector', lh_checksum_crc32_tests_exe, args: ['vector'])
test('checksum_crc32.empty', lh_checksum_crc32_tests_exe, args: ['empty'])
test('checksum_crc32.incremental', lh_checksum_crc32_tests_exe, args: ['incremental'])
test('checksum_crc32.detects', lh_checksum_crc32_tests_exe, args: ['detects'])
test('checksum_crc32.null', lh_checksum_crc32_tests_exe, args: ['null'])
