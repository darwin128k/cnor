cnor_part(cnor_fs_block block.c)
target_link_libraries(cnor_fs_block PRIVATE lh_math_pow2)
target_link_libraries(cnor_fs_block PUBLIC lh_bool lh_size lh_numeric_fixed)
