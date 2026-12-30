cnor_part(cnor_vfs vfs.c)
target_link_libraries(cnor_vfs PUBLIC cnor_fs_path cnor_text)
target_link_libraries(cnor_vfs PUBLIC cnor_types)
