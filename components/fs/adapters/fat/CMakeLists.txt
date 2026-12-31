cnor_part(cnor_fs_fat fat.c layout.c chain.c directory.c name.c lfn.c)
target_link_libraries(cnor_fs_fat PUBLIC cnor_fs_block_bytes cnor_fs_path)
target_link_libraries(cnor_fs_fat PRIVATE lh_bit_endian lh_math_range lh_math_align lh_memory_bytes
    lh_text_utf8 lh_text_utf16)
target_link_libraries(cnor_fs_fat PUBLIC lh_bool lh_null lh_size lh_numeric_fixed)
