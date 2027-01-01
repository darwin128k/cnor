# Shared build conventions, not a global source or include directory.
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
# CMake before 3.21 does not pass the C11 mode to MSVC. Request it explicitly
# and preserve the minimum CMake version.
if(CMAKE_C_COMPILER_ID STREQUAL "MSVC" AND MSVC_VERSION GREATER_EQUAL 1928
        AND NOT CNOR_MSVC_C_MODE_SET)
    add_compile_options("$<$<COMPILE_LANGUAGE:C>:/std:c11>")
    set(CNOR_MSVC_C_MODE_SET ON)
endif()
get_filename_component(CNOR_REPO_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(CNOR_COMPONENTS "${CNOR_REPO_ROOT}/components")
set(CNOR_LH_ROOT "${CNOR_REPO_ROOT}/libs/lh")

# LH needs the freestanding compiler headers, such as limits.h. Expose exactly
# those directories, so that no C library header is visible to a CNOR part.
set(CNOR_FREESTANDING_HEADERS)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    foreach(name include include-fixed)
        execute_process(COMMAND "${CMAKE_C_COMPILER}" -print-file-name=${name}
            OUTPUT_VARIABLE directory OUTPUT_STRIP_TRAILING_WHITESPACE)
        file(TO_CMAKE_PATH "${directory}" directory)
        if(IS_ABSOLUTE "${directory}" AND IS_DIRECTORY "${directory}")
            list(APPEND CNOR_FREESTANDING_HEADERS "-isystem${directory}")
        endif()
    endforeach()
    if(CNOR_FREESTANDING_HEADERS)
        list(APPEND CNOR_FREESTANDING_HEADERS -nostdinc -D_LIBC_LIMITS_H_)
    endif()
endif()

include("${CMAKE_CURRENT_LIST_DIR}/tests.cmake")

function(cnor_part name)
    add_library(${name} STATIC ${ARGN})
    if(IS_DIRECTORY "${PROJECT_SOURCE_DIR}/include")
        target_include_directories(${name} PUBLIC "${PROJECT_SOURCE_DIR}/include")
    endif()
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${name} PRIVATE -ffreestanding ${CNOR_FREESTANDING_HEADERS}
            -Wall -Wextra -Wpedantic -Werror)
    endif()
    if(CNOR_BUILD_X86_MULTIBOOT)
        target_compile_options(${name} PRIVATE ${CNOR_X86_C_FLAGS})
    endif()
    if(CNOR_BUILD_ARM_VERSATILE OR CNOR_BUILD_ARM_DB2010 OR CNOR_BUILD_ARM_VERSATILE_XIP)
        target_compile_options(${name} PRIVATE ${CNOR_ARM_C_FLAGS})
    endif()
endfunction()

# Import the LH submodule for the selected target. CNOR links its foundation,
# lh_core, and hosted tests link lh_test, so nothing else of LH is compiled.
function(cnor_require_lh)
    if(TARGET lh_core)
        return()
    endif()
    if(NOT EXISTS "${CNOR_LH_ROOT}/CMakeLists.txt")
        message(FATAL_ERROR "Run git submodule update --init libs/lh")
    endif()

    # CNOR owns the operating system and uses neither the host services nor
    # the web, script and compression parts of LH.
    foreach(name LH_BUILD_TESTS LH_BUILD_BENCH LH_BUILD_DOCS LH_LIBRARY_OPTION_OS
            LH_LIBRARY_OPTION_OS_WINDOW LH_LIBRARY_OPTION_OS_WERROR LH_LIBRARY_OPTION_WEB
            LH_LIBRARY_OPTION_JS LH_LIBRARY_OPTION_COMPRESS LH_LIBRARY_OPTION_SQL_SQLITE)
        set(${name} OFF)
    endforeach()
    # String options are cache entries, which would discard normal variables.
    set(LH_LIBRARY_OPTION_LTO OFF CACHE STRING "Release LTO of the LH submodule")
    # No CNOR part may depend on a C library through LH.
    set(LH_LIBRARY_OPTION_MEMORY_STD_BACKEND OWN CACHE STRING "LH memory without a C library")

    set(flags)
    if(CNOR_BUILD_X86_MULTIBOOT)
        set(flags ${CNOR_X86_C_FLAGS})
        # The host processor name would export SSE flags to every consumer,
        # and the SIMD probes do not see the native target flags.
        set(CMAKE_SYSTEM_PROCESSOR none)
        foreach(tier SSE2 SSSE3 AVX2 AESNI)
            set(LH_SIMD_HAVE_${tier} OFF)
        endforeach()
    elseif(CNOR_BUILD_ARM_VERSATILE OR CNOR_BUILD_ARM_DB2010 OR CNOR_BUILD_ARM_VERSATILE_XIP)
        set(flags ${CNOR_ARM_C_FLAGS})
    endif()
    if(flags)
        # A kernel can then drop every function that it does not use.
        list(APPEND flags -ffunction-sections -fdata-sections)
        set(LH_POSITION_INDEPENDENT_CODE OFF)
        set(LH_LIBRARY_OPTION_THREAD_LOCAL OFF)
        set(LH_LIBRARY_OPTION_ATOMIC CRITICAL CACHE STRING "LH atomics without an operating system")
        set(LH_LIBRARY_OPTION_REAL NONE CACHE STRING "LH real type without floating point")
    endif()

    add_subdirectory("${CNOR_LH_ROOT}" "${CMAKE_BINARY_DIR}/libs/lh" EXCLUDE_FROM_ALL)
    target_compile_options(lh_core PRIVATE ${flags})
    target_compile_options(lh_test PRIVATE ${flags})
    # CNOR's strict warnings apply to its own code, not to the submodule headers.
    foreach(target lh_core lh_test)
        get_target_property(directories ${target} INTERFACE_INCLUDE_DIRECTORIES)
        set_target_properties(${target} PROPERTIES
            INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${directories}")
    endforeach()
endfunction()

# A standalone project imports only its declared sibling dependencies.
function(cnor_require name target)
    if(NOT TARGET ${target})
        set(CNOR_AGGREGATE_TESTS OFF)
        set(CNOR_SELECTED_PROJECTS OFF)
        add_subdirectory("${CNOR_COMPONENTS}/${name}"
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
