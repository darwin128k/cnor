cnor_part(cnor_fat16 fat16.c layout.c chain.c directory.c)
target_include_directories(cnor_fat16 PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_fat16 PUBLIC cnor_block_bytes cnor_fs_path)
