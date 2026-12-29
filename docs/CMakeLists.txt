find_package(Doxygen REQUIRED)

configure_file(Doxyfile.in Doxyfile @ONLY)
add_custom_target(cnor_docs
    COMMAND "${DOXYGEN_EXECUTABLE}" "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT "Generate CNOR API documentation"
    VERBATIM)
