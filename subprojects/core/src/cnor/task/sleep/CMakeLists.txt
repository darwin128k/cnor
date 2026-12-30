cnor_part(cnor_sleep sleep.c)
target_link_libraries(cnor_sleep PUBLIC cnor_deadline cnor_scheduler)
target_link_libraries(cnor_sleep PUBLIC cnor_foundation cnor_types)
