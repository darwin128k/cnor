lh_bit_endian_tests_exe = executable('lh_bit_endian_tests',
    'test.c',
    dependencies: [
        lh_bit_endian_dep,
    ],
)

test('bit.endian.read_le', lh_bit_endian_tests_exe, args: ['read_le'])
test('bit.endian.read_be', lh_bit_endian_tests_exe, args: ['read_be'])
test('bit.endian.write_le', lh_bit_endian_tests_exe, args: ['write_le'])
test('bit.endian.write_be', lh_bit_endian_tests_exe, args: ['write_be'])
test('bit.endian.limits', lh_bit_endian_tests_exe, args: ['limits'])
