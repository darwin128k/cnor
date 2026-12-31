cnor_part(cnor_fs_gpt gpt.c)
target_link_libraries(cnor_fs_gpt PUBLIC cnor_fs_block)
target_link_libraries(cnor_fs_gpt PUBLIC lh_core)
