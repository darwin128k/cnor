cnor_part(cnor_fdt fdt.c)
target_include_directories(cnor_fdt PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_fdt PUBLIC cnor_text)
target_link_libraries(cnor_fdt PRIVATE cnor_binary cnor_math cnor_memory_bytes cnor_memory_view)
