# Shared conventions only: no global include directories.
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(MSVC AND MSVC_VERSION GREATER_EQUAL 1928 AND NOT LH_MSVC_C_MODE_SET)
    add_compile_options("$<$<COMPILE_LANGUAGE:C>:/std:c11>")
    set(LH_MSVC_C_MODE_SET ON)
endif()
get_filename_component(LH_COMPONENTS "${CMAKE_CURRENT_LIST_DIR}/../components" ABSOLUTE)

if(NOT DEFINED LH_COMPILE_OPTIONS)
    set(LH_COMPILE_OPTIONS "" CACHE STRING "Additional compile options for LH native libraries")
endif()

function(lh_part name)
    add_library(${name} STATIC ${ARGN})
    if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include")
        target_include_directories(${name} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
    endif()
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${name} PRIVATE -ffreestanding -Wall -Wextra -Wpedantic -Werror)
    endif()
    target_compile_options(${name} PRIVATE ${LH_COMPILE_OPTIONS})
endfunction()

macro(lh_component_tests)
    if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
        include(CTest)
        set(LH_PROJECT_TESTS ${BUILD_TESTING})
    else()
        set(LH_PROJECT_TESTS ${LH_AGGREGATE_TESTS})
    endif()
endmacro()

function(lh_require part target)
    if(NOT TARGET ${target})
        set(LH_AGGREGATE_TESTS OFF)
        add_subdirectory("${LH_COMPONENTS}/${part}"
            "${CMAKE_BINARY_DIR}/dependencies/lh/${part}" EXCLUDE_FROM_ALL)
    endif()
endfunction()

# The aggregate includes each component once, including any component that a
# consumer imported before the aggregate.
macro(lh_add_component part target)
    if(NOT TARGET ${target})
        add_subdirectory(components/${part})
    endif()
endmacro()
