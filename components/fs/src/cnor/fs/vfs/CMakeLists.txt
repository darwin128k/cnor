cnor_part(cnor_fs_vfs vfs.c)
target_link_libraries(cnor_fs_vfs PUBLIC cnor_fs_path lh_text)
target_link_libraries(cnor_fs_vfs PUBLIC lh_bool lh_null lh_size lh_numeric_fixed)
