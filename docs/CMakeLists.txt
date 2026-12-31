find_package(Doxygen REQUIRED)

set(CNOR_DOXYGEN_INPUT " \"${PROJECT_SOURCE_DIR}/libs/lh/components\"")
foreach(part components/core components/fs components/device components/runtime components/system components/platform)
    foreach(dir include src tests adapters targets)
        set(path "${PROJECT_SOURCE_DIR}/${part}/${dir}")
        if(IS_DIRECTORY "${path}")
            string(APPEND CNOR_DOXYGEN_INPUT " \"${path}\"")
        endif()
    endforeach()
endforeach()

configure_file(Doxyfile.in Doxyfile @ONLY)
add_custom_target(cnor_docs
    COMMAND "${DOXYGEN_EXECUTABLE}" "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT "Generate CNOR API documentation"
    VERBATIM)
