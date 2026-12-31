cnor_part(cnor_versatile_handoff handoff.c)
target_link_libraries(cnor_versatile_handoff PUBLIC lh)
target_include_directories(cnor_versatile_handoff PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_versatile_handoff PUBLIC cnor_boot)
