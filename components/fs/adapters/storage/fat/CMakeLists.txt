cnor_part(cnor_fat fat.c layout.c chain.c directory.c name.c lfn.c)
target_include_directories(cnor_fat PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_fat PUBLIC cnor_block_bytes cnor_fs_path)
target_link_libraries(cnor_fat PRIVATE lh_binary lh_math lh_memory_bytes lh_text_utf8
    lh_text_utf16)
target_link_libraries(cnor_fat PUBLIC lh_types)
