cmake_minimum_required(VERSION 3.10)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(parts core fs device runtime system platform)
set(organization components libs libs/lh/include libs/lh/src libs/lh/tests libs/lh/tests/src)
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
