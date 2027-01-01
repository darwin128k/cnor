cnor_part(cnor_multiboot memory.c handoff.c command.c)
target_link_libraries(cnor_multiboot PUBLIC lh_core)
target_include_directories(cnor_multiboot PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_multiboot PUBLIC cnor_boot)
