cnor_part(cnor_db2010_mstick mstick.c)
target_link_libraries(cnor_db2010_mstick PUBLIC cnor_types)
target_include_directories(cnor_db2010_mstick PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_db2010_mstick PUBLIC cnor_mstick_pro cnor_device)
