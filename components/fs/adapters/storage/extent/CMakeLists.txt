cnor_part(cnor_extent extent.c)
target_include_directories(cnor_extent PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_extent PUBLIC cnor_block_bytes cnor_fs_path lh_text)
target_link_libraries(cnor_extent PUBLIC lh_types)
