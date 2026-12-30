cnor_part(cnor_db2010_keypad_matrix matrix.c)
target_include_directories(cnor_db2010_keypad_matrix PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_db2010_keypad_matrix PUBLIC cnor_input)
