cnor_part(cnor_fs_fat fat.c layout.c chain.c directory.c name.c lfn.c)
target_link_libraries(cnor_fs_fat PUBLIC cnor_fs_block_bytes cnor_fs_path)
target_link_libraries(cnor_fs_fat PRIVATE cnor_math_range cnor_fs_utf16)
target_link_libraries(cnor_fs_fat PUBLIC lh)
