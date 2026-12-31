lh_checksum_crc32_lib = static_library('lh_checksum_crc32',
    'crc32.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_checksum_crc32_dep = declare_dependency(
    link_with: lh_checksum_crc32_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
