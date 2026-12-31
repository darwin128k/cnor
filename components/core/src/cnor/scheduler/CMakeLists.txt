cnor_part(cnor_scheduler scheduler.c)
target_link_libraries(cnor_scheduler PUBLIC cnor_event)
target_link_libraries(cnor_scheduler PUBLIC lh_bool lh_null lh_size)
