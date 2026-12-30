cnor_part(cnor_boot boot.c)
target_link_libraries(cnor_boot PUBLIC cnor_memory_map cnor_pixel)
target_link_libraries(cnor_boot PUBLIC cnor_foundation cnor_types)
