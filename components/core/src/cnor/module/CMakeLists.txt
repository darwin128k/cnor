cnor_part(cnor_module module.c)
target_link_libraries(cnor_module PUBLIC cnor_boot)
target_link_libraries(cnor_module PUBLIC lh_bool lh_null lh_config lh_size lh_numeric_fixed lh_addr)
