cnor_part(cnor_boot boot.c)
target_link_libraries(cnor_boot PUBLIC cnor_memory_map lh_draw_pixel)
target_link_libraries(cnor_boot PUBLIC lh_bool lh_config lh_size lh_numeric_fixed lh_addr)
