cmake_minimum_required(VERSION 3.10)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(parts core fs device runtime system platform)
set(organization components libs libs/lh/components libs/lh/cmake)
# All packaging ancestors before the logical lh namespace are excluded.
file(GLOB_RECURSE lh_headers RELATIVE "${root}" "${root}/libs/lh/components/*.h")
foreach(header IN LISTS lh_headers)
    if(header MATCHES "^(libs/lh/components/.+)/(include|src|tests/src)/lh/")
        set(component "${CMAKE_MATCH_1}")
        set(layout "${CMAKE_MATCH_2}")
        list(APPEND organization "${component}/${layout}")
        if(layout STREQUAL "tests/src")
            list(APPEND organization "${component}/tests")
        endif()
        while(NOT component STREQUAL "libs/lh/components")
            list(APPEND organization "${component}")
            get_filename_component(component "${component}" DIRECTORY)
        endwhile()
    endif()
endforeach()
# Source-only and test-only layout directories may contain no headers.
file(GLOB_RECURSE lh_c_sources RELATIVE "${root}" "${root}/libs/lh/components/*.c")
foreach(source IN LISTS lh_c_sources)
    if(source MATCHES "^(libs/lh/components/.+)/(src|tests/src)/lh/")
        list(APPEND organization "${CMAKE_MATCH_1}/${CMAKE_MATCH_2}")
        if(CMAKE_MATCH_2 STREQUAL "tests/src")
            list(APPEND organization "${CMAKE_MATCH_1}/tests")
        endif()
    endif()
endforeach()
list(REMOVE_DUPLICATES organization)
foreach(part IN LISTS parts)
    set(project "components/${part}")
    list(APPEND organization "${project}")
    foreach(dir include src tests tests/src adapters targets tests/src/adapters)
        if(IS_DIRECTORY "${root}/${project}/${dir}")
            list(APPEND organization "${project}/${dir}")
        endif()
    endforeach()
endforeach()
list(APPEND organization
    components/fs/adapters/storage
    components/fs/tests/src/adapters/storage
    components/fs/tests/src/cnor/storage
    components/platform/adapters/boot
    components/platform/adapters/description
    components/platform/adapters/hardware
    components/platform/targets/arm/db2010/storage
    components/platform/tests/src/adapters/boot
    components/platform/tests/src/adapters/description
    components/platform/tests/src/adapters/hardware
    components/runtime/adapters/crypto
    components/runtime/tests/src/adapters/crypto)
foreach(dir IN LISTS organization)
    if(IS_DIRECTORY "${root}/${dir}" AND NOT EXISTS "${root}/${dir}/.namespace-ignore")
        message(FATAL_ERROR "Missing organizational namespace marker: ${dir}")
    endif()
endforeach()

# Keep all markers empty, including any organizational directories added later.
file(GLOB_RECURSE markers LIST_DIRECTORIES false
    "${root}/components/.namespace-ignore" "${root}/libs/.namespace-ignore")
foreach(marker IN LISTS markers)
    file(READ "${marker}" content LIMIT 1 HEX)
    if(NOT content STREQUAL "")
        message(FATAL_ERROR "Namespace marker is not empty: ${marker}")
    endif()
    if(marker MATCHES "/(cnor|lh)/\\.namespace-ignore$")
        message(FATAL_ERROR "A logical cnor or lh namespace must not be excluded: ${marker}")
    endif()
endforeach()
# LH must remain extractable without any CNOR source or build contract.
file(GLOB_RECURSE lh_files LIST_DIRECTORIES false
    "${root}/libs/lh/*.c" "${root}/libs/lh/*.h" "${root}/libs/lh/*.S"
    "${root}/libs/lh/*.cmake" "${root}/libs/lh/CMakeLists.txt"
    "${root}/libs/lh/meson.build" "${root}/libs/lh/meson_options.txt")
foreach(source IN LISTS lh_files)
    file(READ "${source}" content)
    if(content MATCHES "(^|[^A-Za-z0-9_])(cnor_|CNOR_|cnor/)")
        message(FATAL_ERROR "LH references a CNOR namespace: ${source}")
    endif()
endforeach()
list(LENGTH markers count)
message(STATUS "CNOR namespace markers checked: ${count}")
