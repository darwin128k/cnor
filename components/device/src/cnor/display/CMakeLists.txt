cnor_part(cnor_display display.c)
target_link_libraries(cnor_display PUBLIC lh_pixel)
target_link_libraries(cnor_display PRIVATE lh_math)
target_link_libraries(cnor_display PUBLIC lh_types)
