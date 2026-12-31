cnor_part(cnor_kernel kernel.c)
target_link_libraries(cnor_kernel PUBLIC cnor_module)
target_link_libraries(cnor_kernel PUBLIC lh_config lh_size lh_numeric_fixed lh_addr)
