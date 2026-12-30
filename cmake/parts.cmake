# Shared build conventions, not a global source or include directory.
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
# MSVC has no C99 mode. Its modern C11 mode supplies the actual C99 _Bool
# keyword instead of relying on the legacy standard-header compatibility layer.
# Preserve C99 source and the minimum CMake version.
if(CMAKE_C_COMPILER_ID STREQUAL "MSVC" AND MSVC_VERSION GREATER_EQUAL 1928
        AND NOT CNOR_MSVC_C_MODE_SET)
    add_compile_options("$<$<COMPILE_LANGUAGE:C>:/std:c11>")
    set(CNOR_MSVC_C_MODE_SET ON)
endif()
get_filename_component(CNOR_REPO_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(CNOR_SUBPROJECTS "${CNOR_REPO_ROOT}/subprojects")

function(cnor_part name)
    add_library(${name} STATIC ${ARGN})
    if(IS_DIRECTORY "${PROJECT_SOURCE_DIR}/include")
        target_include_directories(${name} PUBLIC "${PROJECT_SOURCE_DIR}/include")
    endif()
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${name} PRIVATE -ffreestanding -Wall -Wextra -Wpedantic -Werror)
    endif()
    if(CNOR_BUILD_X86_MULTIBOOT)
        target_compile_options(${name} PRIVATE ${CNOR_X86_C_FLAGS})
    endif()
    if(CNOR_BUILD_ARM_VERSATILE OR CNOR_BUILD_ARM_DB2010 OR CNOR_BUILD_ARM_VERSATILE_XIP)
        target_compile_options(${name} PRIVATE ${CNOR_ARM_C_FLAGS})
    endif()
endfunction()

# A standalone project imports only its declared sibling dependencies.
function(cnor_require name target)
    if(NOT TARGET ${target})
        set(CNOR_AGGREGATE_TESTS OFF)
        set(CNOR_SELECTED_PROJECTS OFF)
        add_subdirectory("${CNOR_SUBPROJECTS}/${name}"
            "${CMAKE_BINARY_DIR}/dependencies/${name}" EXCLUDE_FROM_ALL)
    endif()
endfunction()

# Dependencies must not register unrelated tests in a standalone build.
macro(cnor_project_tests)
    set(CNOR_PROJECT_TESTS OFF)
    set(CNOR_PART_EXCLUDE EXCLUDE_FROM_ALL)
    if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
        include(CTest)
        set(CNOR_PROJECT_TESTS ${BUILD_TESTING})
        unset(CNOR_PART_EXCLUDE)
    elseif(CNOR_AGGREGATE_TESTS)
        set(CNOR_PROJECT_TESTS ON)
        unset(CNOR_PART_EXCLUDE)
    elseif(CNOR_SELECTED_PROJECTS)
        unset(CNOR_PART_EXCLUDE)
    endif()
endmacro()
