cnor_part(cnor_kernel kernel.c)
target_link_libraries(cnor_kernel PUBLIC cnor_module)
target_link_libraries(cnor_kernel PUBLIC cnor_foundation cnor_types)
