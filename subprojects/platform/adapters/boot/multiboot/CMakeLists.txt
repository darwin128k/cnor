cnor_part(cnor_multiboot memory.c handoff.c)
target_include_directories(cnor_multiboot PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_multiboot PUBLIC cnor_boot)
target_link_libraries(cnor_multiboot PRIVATE cnor_binary)
