cnor_part(cnor_display display.c)
target_link_libraries(cnor_display PUBLIC cnor_pixel)
target_link_libraries(cnor_display PRIVATE cnor_math)
target_link_libraries(cnor_display PUBLIC cnor_types)
