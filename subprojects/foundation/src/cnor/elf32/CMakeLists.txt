cnor_part(cnor_elf32 elf32.c)
target_link_libraries(cnor_elf32 PRIVATE cnor_binary cnor_math cnor_memory_view)
target_link_libraries(cnor_elf32 PUBLIC cnor_types)
